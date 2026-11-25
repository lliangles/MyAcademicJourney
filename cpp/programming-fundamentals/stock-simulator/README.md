# C++ 物件導向視窗股票交易模擬遊戲

大一「程式設計（物件導向與視窗程式）」專題，以 **Borland C++Builder 6 (VCL)** 開發的 50 日多股票交易模擬遊戲。玩家可於視窗介面進行三檔不同波動率股票的買賣、融資借還款，並與多位具備獨立參數的電腦均值回歸策略對手同場競爭淨資產排行榜。

## 類別架構

```mermaid
classDiagram
    class Stock {
        -AnsiString nm, sym
        -double hist[100]
        -int cnt
        -double vol
        +GetPrice() double
        +PushPrice(double p)
        +GetMA(int n) double
        +GetATR(int n) double
    }

    class Wa {
        -double cash
        -int shares[3]
        -double debt
        +GetCash() double
        +GetShares(int idx) int
        +GetDebt() double
        +Equity(Stock s[]) double
    }

    class DO {
        <<utility / friend of Wa>>
        +BuySellStock(Wa&, Stock[], int, int, bool)$ bool
        +Borrow(Wa&, double)$
        +Repay(Wa&, double)$
        +DSet(Wa&, Stock[])$
    }

    class PC {
        <<abstract>>
        #AnsiString nm
        #Wa p
        +virtual ~PC()
        +GetPCName() AnsiString
        +GetEquity(Stock s[]) double
        +toDSet(Stock stocks[])
        +Run(Stock s[])*
        +SortPC(PC**, int, Stock[])$
    }

    class MRS {
        -int maPrd, atrPrd
        -double mult
        -Position pos[3]
        -tryBuy(int, Stock[], double, double)
        +Run(Stock s[])
    }

    class TForm1 {
        -PC** bots
        -int n, day
        -Wa myP
        -Stock stk[3]
        +Log(AnsiString msg)
    }

    PC <|-- MRS : 繼承
    PC *-- Wa : 組合 (擁有錢包)
    DO ..> Wa : friend 存取修改
    TForm1 o-- PC : 管理多型陣列 PC**
    TForm1 *-- Wa : 玩家錢包
    TForm1 *-- Stock : 3 檔股票
```

## 系統規則與策略設計

### 1. 交易成本與融資風控（`DO`）
- **買賣成本**：比照台股規則，買賣皆收 `0.1425%` 手續費（未滿 20 元以 20 元計），賣出另扣 `0.3%` 證交稅。
- **融資與斷頭結算（`DO::DSet`）**：
  - 每次借款或還款固定收取 20 元手續費，每日結算負債累計 `0.1%` 利息。
  - 維持率計算為 `(總資產 / 負債) × 100%`；若低於 `130%`，系統自動強制賣出所有持股並以現金扣款清償負債。

### 2. 電腦均值回歸策略（`MRS`, Mean Reversion Strategy）
開局先預跑 20 天歷史價格以供計算技術指標，並隨機賦予每位電腦對手不同性格（`MA` 5–30 日、`ATR` 6–20 日、通道倍數 `mult` 0.5–2.0）：
- **分批買進（`tryBuy`）**：當股價跌破 `MA - mult × ATR`，依持倉階段（`state` 0–3）逐步投入當前現金的 `15% → 20% → 25% → 30%` 進場，並動態更新加權平均成本 `avgCost`。
- **出場條件**：當股價突破 `MA + mult × ATR`，或單檔持股未實現報酬率達 `+15%`（停利）或 `-15%`（停損）時全數賣出並重置持倉狀態。

## OOP 實作學習筆記

以下整理自開發本專題時實際應用與踩坑後記錄的物件導向概念（詳見 `Unit1.h` 與 `Unit1.cpp` 內註解）：

- **封裝與 `friend` 職責單一化**：`Wa`（錢包）將 `cash`、`shares`、`debt` 設為 `private`，對外僅開放 `const` 唯讀查詢；所有會改變帳務狀態的操作統一集中於 `friend class DO`。就連 `TForm1` 也不直接碰觸電腦的 `Wa`，而是呼叫 `PC::toDSet()` 委派結算，維持邊界清晰。
- **多型與虛擬解構子（`virtual ~PC()`）**：`TForm1` 以父類別指標陣列 `PC** bots` 存放子類別 `MRS` 物件（向上轉型），每日統一透過純虛擬函式 `bots[i]->Run(stk)` 驅動策略。因透過 `PC*` 指標執行 `delete`，父類別解構子必須宣告 `virtual`，否則重置或關閉視窗時會略過子類別解構子。
- **初始化列表與 `const` 成員函式**：使用建構子初始化列表（如 `Stock(...): nm(n), sym(s), cnt(1), vol(v)`）在進入函式主體前完成初始化，並將唯讀查詢函式標記為 `const` 確保不誤改狀態。
- **編譯器版本差異（BCB6 vs C++11）**：課堂教材介紹以 `override` 標註覆寫，但在實作時發現 Borland C++Builder 6 尚未支援 C++11 的 `override` 關鍵字，故依舊版標準使用 `virtual` 宣告覆寫。

## 專案檔案與開啟方式

```text
stock-simulator/
├── Project1.bpr    # C++Builder 6 專案設定檔
├── Project1.cpp    # VCL 視窗應用程式進入點
├── Unit1.h         # Stock / Wa / DO / PC / MRS 與 TForm1 類別宣告
├── Unit1.cpp       # 交易規則、均值回歸策略與介面事件實作
└── Unit1.dfm       # VCL 表單版面定義檔
```

- **開啟方式**：使用 **Borland C++Builder 6** 開啟 `Project1.bpr` 即可建置與執行（為維持倉庫乾淨與安全，本倉庫不收錄預編譯之 `.exe` 執行檔）。
