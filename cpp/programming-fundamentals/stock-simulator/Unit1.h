//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <cmath>
//--------------------------股票
class Stock{
private:
    AnsiString nm,sym;//name and 代號
    double hist[100];//只存100回合的歷史(一回合一天)其實總共只有50+20=70回合的歷史就夠了
    int cnt;//目前有幾回合的歷史（form一開始會先偷跑20天所以不用擔心）
    double vol;//波動率(每日價格波動程度)
public:
    Stock():cnt(0),vol(0.1){}//預設建構子(不必傳入參數就能呼叫)
    /*
    tips:
    1. 初始化列表（: 後的區域）直接初始化成員變數可在建構子主體執行前就完成，這只能在建構子中使用且只能用於成員變數的初始化。
    2. 常數(const)型態不允許在建立後重新賦'成員變數'值(但如果只是傳入參數可以)
    */
    Stock(AnsiString n,AnsiString s,double p0,double v):nm(n),sym(s),cnt(1),vol(v){//帶參數建構子(自己寫的因需傳入參數)
        hist[0]=p0;//p0為第一回合的價格
    }
    //常數(const)成員函式不允許修改物件的成員變數(唯讀函式)，所以GetName()、GetPrice()、GetVol()、GetCnt()、GetMA()、GetATR()都不會修改物件的狀態
    AnsiString getName()const{return nm;}//回傳股票名稱
    double GetPrice()const{return cnt>0 ? hist[cnt-1] : 0;}//若有資料回傳目前價格
    double GetVol()const{return vol;}//用在NextPrices()時決定價格幅度  
    int GetCnt()const{return cnt;}//回合數 
    void PushPrice(double p){//將新價格存入歷史
        if(cnt<100){//如果還有空間再存入
            hist[cnt++]=p;//先存入hist[cnt]再將cnt加1(後置遞增)
        }
    }
    double GetMA(int n)const{
        //原定義是計算過去n天的平均價格，但如果n超過現有歷史則只算現有的天數
        if(n>cnt)n=cnt;//如果要求的天數超過現有歷史則只算現有的
        double sum=0;
        for(int i=cnt-n;i<cnt;i++){//從cnt-n到cnt-1(今天)因為cnt是總回合數且陣列索引從0開始
            sum+=hist[i];
        }
        return sum/n;//回傳平均價格
    }
    //ATR(平均TR)由於有正式公式，但遊戲一天只有一種價格故此處盡量簡化但仍保留ATR的概念
    double GetATR(int n)const{
        //ATR是過去n天的平均TR
        //開始前會先PushPrice跑20天歷史且有限制電腦抓取日在6到20所以一定夠算
        double sum=0;
        for(int i=cnt-n;i<cnt;i++){//從cnt-n到cnt-1(今天)計算每一天的真實區間
            double high=hist[i]+0.5*vol*hist[i];//假設最高價是當日價格再加上一半波動率
            double low=hist[i]-0.5*vol*hist[i];//假設最低價是當日價格減去一半波動率
            double Close=hist[i-1];//前一天的收盤價
            //TR定義
            //A:high-low
            //B:|high-Close|
            //C:|low-Close|
            double A=high-low,B=abs(high-Close),C=abs(low-Close);//真實區間取三者最大值
            double tr=(A>B&&A>C)?A:(B>C?B:C);//三者比較取最大值
            sum+=tr;
        }
        return sum/n;//回傳平均TR
    }
};
//----------------------------錢包 和 DO
class DO;//前置宣告DO類別(之後要friend DO所以要先宣告讓編譯器知道DO)

class Wa{//錢包類別(現金、持股數量、欠款)(wallet)
private:
    double cash;//現金
    int shares[3];//三檔股票的持股數量
    double debt;//欠款
    friend class DO;//DO類別可以存取wa的私有成員(實際做買賣借款還款等)
public:
    Wa():cash(1000000.0),debt(0.0){//預設建構子初始現金100萬，欠款0
        for(int i=0;i<3;i++)shares[i]=0;//三檔股票的持股數量初始為0
    }
    double GetCash()const{return cash;}//回傳現金
    int GetShares(int idx)const{return shares[idx];}//回傳指定股票的持股數量
    double GetDebt()const{return debt;}//回傳欠款
    double Equity(Stock s[])const{//資產-負債=權益(現金+持股市值-欠款)(給非DO類別使用)
        double Assets=cash;//資產初始為現金
        for(int i=0;i<3;i++){//加上每檔股票的市值(持股數量*當前價格)
            Assets+=shares[i]*s[i].GetPrice();
        }
        return Assets-debt;//回傳權益(資產-負債)
    }
};

class DO{//唯一能改變錢包內部狀態的類別(買賣借款還款等)
private:    
public:
    // static指不需要實體物件就能呼叫的函式(因為買賣借款還款等操作不需要DO物件本身的狀態，所以可以設為static)
    static bool BuySellStock(Wa &p,Stock s[],int idx,int qty,bool Buy);//買賣股票
    static void Borrow(Wa &p,double amt);//借款
    static void Repay(Wa &p,double amt);//還款
    static void DSet(Wa &p,Stock s[]);//每日結算計息+維持率檢查+強制平倉(有欠款才做)
};
//--------------------------------PC 和 MRSPC(使用均值回歸的PC)
class PC{//PC藍圖
protected://這樣Public繼承PC的MRS版PC就可以存取nm和p
    AnsiString nm;//策略名稱
    Wa p;//PC的錢包物件(包含現金、持股數量、欠款等資訊)(每個PC有自己的)
    //指擁錢包物件(這是一種組合關係，因PC擁有Wa物件)
public:
    PC(AnsiString n):nm(n){}//建構子初始化策略名稱
    virtual ~PC(){}//virtual解構子確保子類別物件被正確銷毀
    /*
    一定要注意
    父類別的解構子一定加virtual(因有子類別繼承父類別)之後有PC** bots之後=new MRS(...)；
    沒有加virtual的話，透過父類別指標PC*去delete物件時只會呼叫父類別的解構子，而子類別（MRS）的解構子會直接被跳過
    */
    AnsiString GetPCName()const{return nm;}//唯讀，回傳PC名稱
    double GetEquity(Stock s[])const{return p.Equity(s);}//唯讀，回傳PC的淨資產(權益)
    void toDSet(Stock stocks[]){//只透過DO做每日結算(不讓form直接存取PC的錢包內部變數，封裝考量)
        DO::DSet(p, stocks);///將錢包交給DO做每日結算(避免form1存取PC的錢包內部變數)
    }
    virtual void Run(Stock s[])=0;//虛擬函式Run必須在繼承PC的子類別(策略)中實作，傳入股票陣列
    static void SortPC(PC** bots, int n, Stock s[]){//讓整個電腦陣列都由大到小排序(淨資產多到少)，以便排行榜顯示
        for(int i=0;i<n-1;i++){
            for(int j=0;j<n-1-i;j++){
                if(bots[j]->GetEquity(s)<bots[j+1]->GetEquity(s)){//如果前一個PC的淨資產小於後一個PC的淨資產則交換位置
                    PC* temp=bots[j];
                    bots[j]=bots[j+1];
                    bots[j+1]=temp;
                }
            }
        }
     }
};

class MRS:public PC{//繼承自PC的均值回歸策略PC類別(Mean Reversion Strategy)
private:
//均值回歸策略為當價格跌破 MA - mult*ATR 時梯狀買入/當價格漲破 MA + mult*ATR 時賣出，但還得考慮持倉狀況和盈虧率等等
//本次為簡化沒做梯狀賣出，為了避免虧損賣出判斷還有加入損益15%就賣獲益15%也賣出
//有實作tryBuy()函式(梯狀買入)和Run()函式(執行動作)
//其中MA是過去maPrd天的平均價格，ATR是過去atrPrd天的平均TR，mult決定上下界與MA的距離(係數)

    int maPrd;//MA日數
    int atrPrd;//ATR日數
    double mult;//係數(決定上下界與MA的距離)
    struct Position{//記錄持倉狀況
       int state;//0=空倉，1到4表加碼階段(跌越多買越多)
       double avgCost;//平均成本
    }pos[3];//股票持倉狀況
    void tryBuy(int idx, Stock s[], double sP,double cash);//階段買入

public:
    //預設建構策略名稱、MA日數、ATR日數和係數
    MRS(AnsiString n,int ma,int atr,double m):PC(n),maPrd(ma),atrPrd(atr),mult(m){
        for(int i=0;i<3;i++) pos[i].state=0;//初始化持倉為0
        for(int i=0;i<3;i++) pos[i].avgCost=0.0;//初始化平均成本為0
    }
    virtual void Run(Stock s[]);//實作PC的Run方法(這是一種多形)
    //實作時要在()後加上override才會複寫()?
    //老師教材有提及實作時要在()後加上override才會確保複寫()，但BCB不支援C++11的override他會報錯，
    //其次父類別PC的Run方法已經是未實作的virtual函式，所以子類別MRS的Run會複寫父類別的Run方法(至少在BCB中是這樣)
};


//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
    //未說明元件僅排版用
    TPanel *Panel3;
    TPanel *Panel4;
    TPanel *Panel5;
    TPanel *Panel6;
    TListBox *LbLog;//交易日誌
    TPanel *Panel2;
    TPanel *Panel7;
    TPanel *Panel8;
    TListBox *LbRank;//排行榜
    TLabel *Label1;
    TEdit *EdN;//PC數量輸入
    TLabel *Label2;
    TButton *btnRst;//重製按鈕
    TLabel *LaRnd;//天數
    TComboBox *cbStk;//玩家選股
    TButton *btnBuy;// 買入按鈕
    TButton *btnSell;//賣出按鈕
    TLabel *Label3;
    TButton *btnBrw;//借款按鈕
    TButton *btnRpy;//還款按鈕
    TButton *btnNext;//下一天按鈕
    TLabel *LaCash;//今日股價
    TLabel *LaStk;//(玩家)持股市值
    TLabel *LaDebt;//(玩家)融資欠款
    TLabel *LaEq;//(玩家)權益(資產-負債)
    TLabel *LaMnt;//(玩家)維持率
    TListBox *LbPrice;//今日股價
    TLabel *Label5;
    TLabel *Label6;
    TLabel *Label7;
    TLabel *Label8;
    TLabel *Label4;
    TLabel *Label9;
    TLabel *Label10;
    TLabel *Label11;
    TLabel *Label12;
    TLabel *Label13;
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall btnBuyClick(TObject *Sender);
    void __fastcall btnSellClick(TObject *Sender);
    void __fastcall btnBrwClick(TObject *Sender);
    void __fastcall btnRpyClick(TObject *Sender);
    void __fastcall btnNextClick(TObject *Sender);
    void __fastcall btnRstClick(TObject *Sender);
    void __fastcall FormCreate(TObject *Sender);


private:	// User declarations
    PC** bots;//指向PC*指標陣列的指標
    int  n;//PC對手數
    int  day;//目前天數(回合)
    Wa   myP;//玩家錢包
    Stock stk[3];//三支股票
    //以下成員函式只有TForm1內部使用，所以放在private區域
    void Set();//初始化環境(遊戲開始和重置)
    void NextPrice();//產生下一天價格(隨機變動)
    void GOday();//更新畫面
    void Rank();
    bool Bankrupt();//玩家是否破產


public:		// User declarations
    __fastcall TForm1(TComponent* Owner);
    void Log(const AnsiString& msg);
    //成員函式(為了要讓其他類別呼叫Log方法來記錄日誌，所以放在public區域)
};

//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif

