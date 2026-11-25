
//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"

#include <stdlib>

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//------------------------------DO類別--------------------------------------
 bool DO::BuySellStock(Wa &p, Stock s[],int idx,int qty,bool Buy){//買賣股票
    double price=s[idx].GetPrice();//y造訪股票，取得指定股票的價格
    //計算交易金額P(成本or收入)
    double P=price*qty;//交易金額(價格*數量)
    double Q=(0.001425*P<20)?20:0.001425*P;//Q手續費0.1425%(至少20元)
    (Buy)?(P+=Q):(P-=Q);//買入成本要加上手續費:賣出收入要扣除手續費
    if(!Buy)P-=0.003*price*qty;//賣出要繳證交稅0.3%，針對賣出交易金額扣除稅金(價格*數量*0.3%)

    bool A=(Buy)?(p.cash<P):(p.shares[idx]<qty);//檢查買賣條件(賣股要夠股，買股要夠錢)
    if(A){//如果不符合條件
        Form1->Log((Buy)?"現金不足...取消買入":"持股不足...取消賣出");//記錄日誌
        return false;//回傳失敗
    }else{//如果符合條件
        p.cash+=((Buy)?(-P):P);//買入扣錢賣出加錢
        p.shares[idx]+= ((Buy)?qty:(-qty));//買入增加持股數量賣出減少持股數量
        Form1->Log(AnsiString((Buy)?("買入 "):("賣出 "))+s[idx].getName()+" x"+AnsiString(qty)+"張,單價 $"+AnsiString((int)price));//記錄日誌
        return true;//回傳成功
    }
   
}
void DO::Borrow(Wa &p, double amt){//借款
    p.cash+=amt;//增加現金
    p.debt+=amt;//增加欠款
    Form1->Log("融資借入 $"+AnsiString((int)amt));
    //手續費20元
    p.cash-=20;
    Form1->Log("手續費 $20 已扣除");
}
void DO::Repay(Wa &p, double amt){//還款
    if(p.debt<=0.0){//如果沒有欠款
        Form1->Log("...目前無負債");
        return;
    }
    double actual=(amt>p.debt)?p.debt:amt;//實際還款金額為min(amt,debt)
    if(p.cash<actual){
        actual=p.cash;//如果現金不足則只能還現金的部分
    }
    if(actual<=0.0){//如果實際還款金額小於等於0
        Form1->Log("現金不夠，無法還款");
        return;
    }
    p.cash-=actual;//扣除現金
    p.debt-=actual;//減少欠款
    //手續費20元
    p.cash-=20;
    Form1->Log("手續費 $20 已扣除");
    Form1->Log("已還款 $"+AnsiString((int)actual));
}
void DO::DSet(Wa &p, Stock s[]){//欠債每日結算，計息+維持率檢查+強制平倉

    Form1->LaMnt->Caption="無維持率";//記錄目前
    if(p.debt<=0.0)return;//如果沒欠款不用執行
    p.debt*=1.001;//每日利息0.1%(累計利息)
    Form1->Log("每日利息增加0.1%,累計至 $"+AnsiString((int)p.debt));//記錄目前欠款金額
    //計算目前總資產(現金+持股市值 )=權益+負債=(現金+持股市值-欠款)+欠款 )
    double CurrentAssets=p.Equity(s)+p.debt;

    double marginRate=CurrentAssets/p.debt*100;//維持率=總資產/欠款*100%
    Form1->LaMnt->Caption="目前維持率: "+AnsiString((int)(marginRate))+"%";//記錄目前維持率
    if(marginRate<130){//如果維持率低於130%則強制平倉
        Form1->Log("維持率低於130%。。執行強制平倉");
        //強制將所有股票賣出
        for(int i=0;i<3;i++){//對每檔股票
            int qty=p.shares[i];//取得持股數量
            if(qty>0){
                BuySellStock(p,s,i,qty,false);//賣出所有持股
            }
        }
        Form1->Log("強制平倉完成。將執行執行強制自動扣款給銀行。");
        //強制扣款還款
        if(p.cash>=p.debt){//如果現金足夠還清欠款
            Repay(p,p.debt);//還清所有欠款
        }else{//如果現金不足以還清欠款
            Repay(p,p.cash);//只能還現金的部分
            Form1->Log("現金不足以還清欠款，剩餘欠款 $"+AnsiString((int)p.debt));
        }
    }
}

//------------------------------MRS類別--------------------------------------
void MRS::tryBuy(int idx, Stock s[], double sP,double cash){//買入
    double Rate=0.0;//根據持倉狀態決定買入現金比例
    switch(pos[idx].state){
        case 0: Rate=0.15;break;//用15%現金
        case 1: Rate=0.20;break;//加20%現金15+20=35%
        case 2: Rate=0.25;break;//加25%現金35+25=60%
        case 3: Rate=0.30;break;//加30%現金60+30=90%
        default:return;//避免階段不合法
    }
    int qty=(int)((cash*Rate)/sP);//計算可買入的股數(現金*比例/目前價格)
    if(qty<=0)return;//如果計算出來的股數小於等於0則不買入
    int X1=p.GetShares(idx);//取得買入前的持股數量X1
    bool B=DO::BuySellStock(p,s,idx,qty,true);//買入計算出的股數
    if(B){//如果買入成功則更新持倉狀態和平均成本
        Form1->Log("【通知】"+GetPCName()+"交易成功");
        int X2=p.GetShares(idx);//取得買入後的持股數量X
        pos[idx].avgCost=(pos[idx].avgCost*X1+qty*sP)/X2;
        //上為更新平均成本=(原平均成本*原持股數量+買入股數*買入價格)/新持股數量
        //但不包含手續費和證交稅(這兩個是設計在DO類別中處理)，設計上平均成本只計算股票本身的成本
        pos[idx].state++;//升級到下一個持倉階段
    }

}

void MRS::Run(Stock s[]){//MRSPC執行動作


    if(p.Equity(s)<0)return;//如果破產就不執行任何操作
    //其實PC不會被斷頭(雖然PC繼承的錢包有錢款，但未來的及實作電腦的借貸決策部分)但保險起見...
    //假設被斷頭的MRSPC階段回到初始狀態(空倉)
    for(int i=0;i<3;i++){//對每檔股票(p是MRS的錢包，s是股票陣列，i是股票索引)
        if(pos[i].state>0 && p.GetShares(i)==0){//如果持倉狀態不為0但實際持股數量為0(被斷頭了)
            pos[i].state=0;//將持倉狀態重置為0(空倉)
            pos[i].avgCost=0.0;//將平均成本重置為0
        }
    }
    for(int i=0;i<3;i++){//對每檔股票
        double sP=s[i].GetPrice();//取得股票當前價格
        int X=p.GetShares(i);//取得持股數量X
        double ma=s[i].GetMA(maPrd);//取得MA
        double atr=s[i].GetATR(atrPrd);//取得ATR
        double lower=ma-mult*atr;//計算下界
        double upper=ma+mult*atr;//計算上界
        if(X>0){//有持股(避免divide by zero)
            double G=(sP-pos[i].avgCost)/pos[i].avgCost;//計算盈虧率G(當前價格-平均成本)/平均成本
            if(sP>upper||G>0.15 || G<-0.15){//有持股且價格高於上界or盈虧率大於15%or小於-15%則賣出
                Form1->Log("【通知】"+GetPCName()+"決定賣出"+AnsiString(X)+"股"+s[i].getName());
                    if(DO::BuySellStock(p,s,i,X,false)){//賣出所有持股
                        pos[i].state=0;//賣出成功後重置持倉狀態為0(空倉)
                        pos[i].avgCost=0.0;//賣出成功後重置平均成本為0
                        continue;//賣出後不再嘗試買入
                    }

                }
            
        }
        if(sP<lower){//如果價格低於下界則嘗試買入
                tryBuy(i,s,sP,p.GetCash());//嘗試買入(傳入股票索引、股票陣列、當前價格和現金)
        }
    }

}
//---------------------------------------------------------------------------

__fastcall TForm1::TForm1(TComponent* Owner): TForm(Owner)//建構子
{
}
//---------------------------------------------------------------------------

void TForm1::Log(const AnsiString& msg){//Form1的public成員函式Log
    LbLog->Items->Add(msg);//將訊息加入日誌清單
    LbLog->ItemIndex=LbLog->Items->Count-1;//自動捲動到最新訊息
}
void TForm1::Rank(){//更新排行榜(ALL)
    struct T{//排行榜項目結構
            AnsiString name;//名稱
            double equity;//淨資產
    };
    int ALL=n+1;//總共要排序的項目數(電腦對手數+玩家)
    T* items=new T[ALL];//建立排行榜項目
    items[0].name="玩家";//第一名是玩家
    items[0].equity=myP.Equity(stk);//取得玩家淨資產
    PC::SortPC(bots,n,stk);//將電腦對手依淨資產排序(由大到小)
    for(int i=0;i<n;i++){//針對電腦陣列
        //->是指標存取成員運算子==(*bots[i]).GetPCName()
        items[i+1].name=bots[i]->GetPCName();//取得電腦對手名稱
        items[i+1].equity=bots[i]->GetEquity(stk);//由其他類別PC的公開唯讀GetEquity取得淨資產(不是直接存取p.Equity)
    }
    //玩家和電腦排序(由大到小)
    for(int i=0;i<ALL-1;i++){//上課教的選擇排序法(每次選出最大值放到前面)
        for(int j=i+1;j<ALL;j++){
            if(items[j].equity>items[i].equity){//如果後面的淨資產大於前面的則交換位置
                T temp=items[i];
                items[i]=items[j];
                items[j]=temp;
            }
        }
    }
    LbRank->Items->Clear();//清空排行榜清單
    for(int i=0;i<ALL;i++){//將排序後的項目加入排行榜清單
        LbRank->Items->Add(AnsiString(i+1)+". "+items[i].name+" - $"+AnsiString((int)items[i].equity));
    }
    delete[]items;//釋放排行榜陣列記憶體   
}
void TForm1::NextPrice(){//產生下一天價格
    Form1->Log("Run");
    for(int i=0;i<3;i++){//對每檔股票
        double p=stk[i].GetPrice();//取得當前價格
        double v=stk[i].GetVol();//取得波動率
        double change=p*v*((rand()%100-50)/100.0);//價格變動=價格*波動率*隨機百分比
        //rand()%100產生0～99，-50後為-50～49，/100.0得到-0.5~0.49
        double np=p+change;//新價格=當前價格+變動
        if(np<5.0)np=5.0;//價格不能低於5元
        stk[i].PushPrice(np);//將新價格存入歷史
    }
}
bool TForm1::Bankrupt(){//檢查玩家是否破產
    return myP.Equity(stk)<=0;//如果權益小於等於0則破產
}
void TForm1::GOday(){//更新畫面並檢查是否破產
    if (Bankrupt()){
        Log("已破產無法操作，點擊重置按鈕重新開始");
            //除了重置按鈕以外的按鈕都設為不可用
            btnBuy->Enabled=0;
            btnSell->Enabled=0;
            btnBrw->Enabled=0;
            btnRpy->Enabled=0;
            btnNext->Enabled=0;
        return;
    }
    LaRnd->Caption="第 "+AnsiString(day)+" /50 日";//更新回合數
    //玩家面板(現金、持股市值、欠款、淨資產、維持率)
    
    LaCash->Caption="現金: $"+AnsiString((int)myP.GetCash());//更新現金
    double sv=0;//持股市值(現金+持股市值-欠款)
    LbPrice->Items->Clear();
    LbPrice->Items->Add("今日股價:");
    for (int i = 0; i < 3; i++) {
        LbPrice->Items->Add(stk[i].getName()+"$"+ AnsiString((int)stk[i].GetPrice()));
    }
   
    for(int i=0;i<3;i++){//對每檔股票
        sv+=myP.GetShares(i)*stk[i].GetPrice();//順便計算(玩家)持股市值
    }
    LaStk->Caption="持股市值: $"+AnsiString((int)sv);//更新持股市值
    LaDebt->Caption="融資欠款: $"+AnsiString((int)myP.GetDebt());//更新欠款
    //維持率是每日結算時才會更新
    LaEq->Caption="淨資產: $"+AnsiString((int)myP.Equity(stk));//更新淨資產
    Rank();//更新排行榜
}

void TForm1::Set(){//視窗建立或者按下重製按鈕時會呼叫到
    //初始化(另外寫一個set()函式是為了在重置按鈕時也能呼叫)
    randomize;//BCB專有初始化函式
    //讀取電腦對手數
    n=(EdN->Text!="")? EdN->Text.ToInt():3;//如果EdN有輸入則轉成整數否則預設為3
    if(n<2)n=2;//最少2個PC

    //建立PC二維指標陣列PC**bots
    bots=new PC*[n];//row指標陣列(每個元素都是指向PC的指標)
    //為什麼大類可以用PC*指標陣列存放MRS物件? 因為MRS是繼承PC的子類別(向上轉型)
    for(int i=0;i<n;i++){
        AnsiString nm="PC"+AnsiString(i+1);//PC被命名為1、2、3.....
        //利用參數賦予不同PC的個性(在買賣上看的天數及係數不同)
        int ma=5+(rand()%26);//MA日數在5到30之間
        int atr=6+(rand()%15);//ATR日數在6到20之間
        double m=0.5+(rand()%16)*0.1;//係數在0.5到2.0之間
        bots[i]=new MRS(nm,ma,atr,m);//MRS的物件但仍然可以將指標存放在PC*指標陣列中(向上轉型)
    }
    cbStk->Items->Clear();//清空股票選單
    cbStk->Items->Add("A");//加入股票A
    cbStk->Items->Add("B");//加入股票B
    cbStk->Items->Add("C");//加入股票C
    cbStk->ItemIndex=0;//預設選擇股票A
    ///玩家按鈕重開
    btnBuy->Enabled=1;
    btnSell->Enabled=1;
    btnBrw->Enabled=1;
    btnRpy->Enabled=1;
    btnNext->Enabled=1;
    day=1;//回合數從1開始
    stk[0]=Stock("股票A","A",100.0,0.3);//建立股票(名稱、代號、初始價格、波動率)
    stk[1]=Stock("股票B","B",100.0,0.1);
    stk[2]=Stock("股票C","C",100.0,0.2);
    for(int i=0;i<20;i++){NextPrice();}//預先產生20天歷史價格(足夠資料計算MA/ATR)
    myP=Wa();//初始化玩家錢包
    LbLog->Items->Clear();//清空日誌
    LbRank->Items->Clear();//清空排行榜
    Log("Game Start, PC :"+AnsiString(n));//記錄模擬開始和電腦對手數
    GOday();//更新畫面
}


//---------------------------------當視窗銷毀時

void __fastcall TForm1::FormDestroy(TObject *Sender)
{
//
    if(bots!=NULL){//釋放記憶
        for(int i=0;i<n;i++)
            if(bots[i]!=NULL){delete bots[i];}//刪除每個PC物件
        delete[] bots;//刪除PC陣列
    }
}
//---------------------------------按鈕------買

void __fastcall TForm1::btnBuyClick(TObject *Sender)
{
//
    int idx=cbStk->ItemIndex;//取得選擇的股票索引
    
    if (idx>=0&&idx<3){//檢查索引是否有效
        //stk是股票陣列，idx是選擇的股票索引，10是購買股數，true表示買入
        DO::BuySellStock(myP, stk, idx,10,true);//買入10股
        GOday();
    }
}
//-------------------------------------------------賣

void __fastcall TForm1::btnSellClick(TObject *Sender)
{
//
    int idx=cbStk->ItemIndex;//取得選擇的股票索引
    if (idx>=0&&idx<3){//檢查索引是否有效
        //stk是股票陣列，idx是選擇的股票索引，10是購買股數，false表示賣出
        DO::BuySellStock(myP, stk, idx,10,false);//賣出10股
        GOday();
    }
}
//-------------------------------------------------借

void __fastcall TForm1::btnBrwClick(TObject *Sender)
{
//
    DO::Borrow(myP, 100000.0);//借款10萬
    GOday();
}
//-------------------------------------------------還

void __fastcall TForm1::btnRpyClick(TObject *Sender)
{
//
    DO::Repay(myP, 100000.0);//還款10萬
    GOday();
}
//------------------------------------------------下一日

void __fastcall TForm1::btnNextClick(TObject *Sender)
{
//
    if(day>=50){ 
        Log("已達 50 日，請按重置重新開始");
        //除了重置按鈕以外的按鈕都設為不可用
            btnBuy->Enabled=0;
            btnSell->Enabled=0;
            btnBrw->Enabled=0;
            btnRpy->Enabled=0;
            btnNext->Enabled=0;
        return; 
    }
    day++;
    NextPrice();
    //電腦依策略操作，並執行每日結算
    for (int i= 0;i<n;i++){
        bots[i]->Run(stk);
        //不直接存取bots[i]->p，因為form不應該知道PC的內部錢包狀態，所以透過toDSet方法將錢包交給DO做每日結算
        bots[i]->toDSet(stk);
    }
    //玩家每日結算
    DO::DSet(myP,stk);
    GOday();//下一日
}
//-----------------------------------------------------重製

void __fastcall TForm1::btnRstClick(TObject *Sender)
{
//
    if(bots!=NULL){//釋放舊的電腦策略物件
        for(int i=0;i<n;i++)
            if(bots[i]!=NULL){delete bots[i];}//刪除每個PC物件(row)
        delete[] bots;//刪除PC列(column)
    }
    Set();//重新初始化環境
}
//------------------------------------------------------當視窗建立時

void __fastcall TForm1::FormCreate(TObject *Sender)
{
//
    Set();//初始化環境
}
//---------------------------------------------------------------------------


