# MyAcademicJourney

資訊管理系課程實作與技術學習紀錄庫，收錄大學階段的個人程式實作、實驗分析與事後技術反思。

> 本倉庫僅收錄個人獨立完成之實作程式碼與整理筆記，不包含課堂簡報、原題考卷與外部教材。

## 專案目錄（已完成實作）

| 階段 / 領域 | 課程 | 專案 | 主要技術 | 內容摘要 |
| --- | --- | --- | --- | --- |
| 大一 / C++ | 程式設計 | [五子棋人機對戰 (`gomoku`)](./cpp/programming-fundamentals/gomoku/) | C++ (CLI) | 在禁用自訂函式與動態陣列的限制下，實作每 10 步旋轉棋盤與 5 層優先序 AI 決策 |
| 大一 / C++ | 程式設計（物件導向） | [股票交易模擬遊戲 (`stock-simulator`)](./cpp/programming-fundamentals/stock-simulator/) | C++ / Borland C++Builder 6 (VCL) | 物件導向視窗應用，實作多型策略對手（均值回歸 MA±ATR）、台股手續費／證交稅與融資維持率斷頭機制 |
| 大一 / AI (WEKA) | 人工智慧概論 | [銀行客群房貸分類實驗 (`ai-weka`)](./ai-weka/) | WEKA (Machine Learning) | 針對小樣本不平衡資料集比較 7 種分類器與前處理流程，並附事後 Data Leakage 技術反思 |

## 目前修課與進階學習脈絡（大二進行中）

在完成大一基礎語法、物件導向與 GUI 工具操作後，目前正往程式實作與系統基礎深化（待個人獨立實作整理完成後將陸續補入對應子目錄）：

- **C++ 進階 → 資料結構（Data Structures）**：延伸大一 C++ 基礎，學習稀疏矩陣環狀串列、雙向串列、廣義串列、二元樹／引線樹／堆積、圖論、排序與雜湊，著重指標操作與時間／空間複雜度分析。
- **人工智慧進階 → Python / Anaconda 實作**：與大一使用 WEKA 圖形介面區隔，轉以 Python（Anaconda 環境）實作資料擷取、技術指標分析與模型訓練流程。
- **資料庫系統（Database Systems）**：ER Model 轉換、正規化（1NF–BCNF）、SQL 查詢與關聯式代數。

## 延伸獨立專題

架構較完整、可獨立運行的應用專案皆獨立建庫維護：

- **[ltc-synth-dataset](https://github.com/lliangles/ltc-synth-dataset)**：台灣長照 2.0 規則式合成資料集（Python / pandas / numpy，MIT 開源），對齊衛福部給付及支付基準並附資料字典與法規治理文件。
- **[care-home-liff-public](https://github.com/lliangles/care-home-liff-public)**：長照輔助系統「沙箱（Sandplay for Elder Care）」LINE LIFF 前端（Vue 3 / Vite），2026 LINE AI 創新創業競賽決賽入圍作品。

## 目錄結構

```text
.
├── README.md
├── .gitignore
├── ai-weka/                                 # 大一｜人工智慧概論（WEKA 實驗與反思）
│   ├── README.md
│   └── dataset_ed.arff
└── cpp/
    └── programming-fundamentals/            # 大一｜C++ 程式設計
        ├── gomoku/                          # 終端機五子棋（結構體 + 旋轉棋盤 + 5 層 AI）
        │   ├── README.md
        │   └── gomoku.cpp
        └── stock-simulator/                 # BCB6 物件導向視窗股票模擬器
            ├── README.md
            ├── Project1.bpr
            ├── Project1.cpp
            ├── Unit1.h
            ├── Unit1.cpp
            └── Unit1.dfm
```

## 開發環境與工具

- **程式語言**：C++（大一實作與資料結構）、Python（Anaconda / 資料分析與專題）、JavaScript / Vue 3（前端專案）
- **機器學習與分析工具**：WEKA、Anaconda (Python)
- **開發工具**：VS Code、Dev-C++、Borland C++Builder 6
