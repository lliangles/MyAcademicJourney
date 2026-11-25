# 銀行客群房貸分類實驗（WEKA）

大一「人工智慧概論」課程實作，使用 WEKA 對小樣本銀行客戶資料集進行資料預處理、多模型分類比較與評估指標分析，並於文末補上事後技術反思（Data Leakage 檢討）。

> 本文件由原課程期末報告去識別化並重構為技術紀錄版本；原始含個人學籍資料之報告 PDF 不收錄於公開倉庫。

## 1. 問題定義與資料集

- **目標**：針對「無車且無子女」之特定銀行客群，預測客戶是否申辦房屋貸款（`mortgage`: `YES` / `NO`）。
- **樣本規模**：130 筆（原始類別分佈為 `NO: 85`、`YES: 45`，屬少數類別不平衡資料集）。
- **欄位說明**：

| 欄位 | 型態 | 說明 | 前處理動作 |
| --- | --- | --- | --- |
| `id` | String | 客戶識別碼 | 移除（無泛化資訊，易造成過擬合） |
| `sex` | Nominal | 性別 (`MALE` / `FEMALE`) | 保留 |
| `region` | Nominal | 居住區域 (`INNER_CITY` / `TOWN` / `RURAL` / `SUBURBAN`) | 保留 |
| `income` | Numeric | 年收入 | 保留（距離／梯度模型另做標準化） |
| `married` | Nominal | 婚姻狀況 (`YES` / `NO`) | 保留 |
| `children` | Numeric | 子女數（本子集全為 `0`） | 移除（零變異特徵，無資訊量） |
| `save_act` | Nominal | 是否開立儲蓄帳戶 (`YES` / `NO`) | 保留 |
| `current_act` | Nominal | 是否開立活期存款帳戶 (`YES` / `NO`) | 保留 |
| `pep` | Nominal | 是否購買個人理財計畫 (`YES` / `NO`) | 保留 |
| `mortgage` | Nominal | **預測目標（Class）**：是否有房貸 (`YES` / `NO`) | 目標欄位 |

## 2. 資料預處理流程

1. **格式轉換與欄位清理**：將原始 CSV 轉為 `.arff`，移除 `id` 與零變異欄位 `children`。
2. **依模型特性區分兩組資料**：
   - **樹狀模型用（J48 / RandomForest）**：決策樹以單一特徵切分並計算資訊增益，可直接處理類別與數值特徵，不需強制編碼或縮放。
   - **距離／梯度模型用（KNN / SMO）**：另行套用 `NominalToBinary`（類別二元化）與 `Standardize`（數值標準化），避免 `income` 尺度遠大於二元特徵而主導距離計算。
3. **類別不平衡處理**：嘗試以 `Resample`（`biasToUniformClass = 1.0`）、`CostSensitiveClassifier` 以及 `FilteredClassifier` 等方式處理 `NO: 85` vs `YES: 45` 的偏態問題（詳見第 5 節反思）。

## 3. 多模型實驗對照（10-fold / 15-fold Cross-Validation）

| 模型 / 方法 | 參數 / 設定 | 正確率 (Accuracy) | 觀察與備註 |
| --- | --- | --- | --- |
| **RandomForest** | 預設 (`K=0`), 10-fold, **Preprocess 先行 Resample** | **93.08%** (121/130) | ⚠️ 含 Data Leakage（見第 5 節檢討） |
| RandomForest | 預設 (`K=0`), 10-fold, 未 Resample | 62.30% | 無洩漏基準線 |
| RandomForest | `numFeatures=1 (K=1)`, 10-fold | 68.50% (89/130) | — |
| RandomForest | `numFeatures=1 (K=1)`, 15-fold | 70.00% | — |
| **J48 決策樹** | `-C 0.25 -M 2`, 15-fold | 75.40% (98/130) | — |
| J48 決策樹 | `-C 0.1 -M 2`, 15-fold | 75.40% (98/130) | — |
| J48 決策樹 | `-C 0.35 -M 2`, 15-fold | 76.92% (100/130) | — |
| J48 決策樹 | `-C 0.4 -M 2`, 15-fold | 77.69% (101/130) | 未外層 Resample 下表現最高之單一設定 |
| **SVM (SMO)** | RBF Kernel, 10-fold | 65.38% | 混淆矩陣 `[85, 0; 45, 0]`，全數預測為 `NO`（無法辨識 `YES`） |
| **KNN (IBk)** | `K=4` | 66.92% (87/130) | 混淆矩陣 `[66, 19; 24, 21]` |
| **AdaBoostM1** | 預設, 10-fold | 64.60% (84/130) | `YES` Recall 僅 `0.289` |
| **CostSensitiveClassifier** | SMO + Cost (2:1) | 57.70% (75/130) | — |
| CostSensitiveClassifier | RandomForest + Cost (3:1) | 65.38% (85/130) | `YES` Recall 提升至 `0.511` |
| **FilteredClassifier** | `FilteredClassifier + Resample (bias=0.5)` | 56.20% (73/130) | 在 CV fold 內部重採樣（無洩漏） |
| FilteredClassifier | `FilteredClassifier + Resample (bias=1.0)` | 55.38% (72/130) | 在 CV fold 內部重採樣（無洩漏） |

## 4. 評估指標學習筆記

實作過程整理了在不平衡二元分類下，單看 Accuracy 容易失真的原因與對應指標：

- **Confusion Matrix**：區分 `TP`、`FP`、`TN`、`FN`；例如 SMO 雖然帳面正確率達 `65.38%`，但從混淆矩陣 `[85, 0; 45, 0]` 可立刻看出它只是全猜多數類 `NO`，對少數類 `YES` 完全失效。
- **F1-Score（調和平均）**：相較算術平均，只要 Precision 或 Recall 其中一項極低，調和平均就會明顯被拉低，能避免「高準確率但漏抓少數類」的假象。
- **ROC 曲線（FPR vs TPR）與 PR 曲線（Recall vs Precision）**：ROC 反映整體區分能力；在類別不平衡時，針對少數類別（`YES`）觀察 PR 曲線更能反映模型在維持 Precision 下抓出正例（Recall）的實際能力。

## 5. 事後技術反思（Retrospective）

回頭檢視這份大一實驗與 [dataset_ed.arff](./dataset_ed.arff)，有兩個最重要的技術收穫：

1. **辨識出 Data Leakage（資料洩漏）成因**：
   - 當時在 WEKA 的 `Preprocess` 分頁中，於 10-fold Cross-Validation **之前**對整份 130 筆資料套用了有放回抽樣 `Resample`（可從 `dataset_ed.arff` 檔頭的 filter 紀錄與多筆完全重複資料列看出）。
   - 有放回重採樣會複製出大量一模一樣的樣本，切分 10-fold 後同一筆資料同時落入訓練集與驗證集，導致 RandomForest 的帳面正確率從 `62.30%` 虛高至 `93.08%`（AUC `0.968`）。
   - 對照附錄中使用 `FilteredClassifier + Resample`（將重採樣封裝於每個 CV fold 內部，僅對訓練折抽樣）得到的 `55.38%–56.20%`，正好具體驗證了**任何依賴資料分佈或重採樣的前處理都必須放進 CV Pipeline 內部**的原則。
2. **從盲目調參轉向假設驅動實驗**：
   - 當時花了不少時間盯著 Accuracy 與 Recall 反覆試參數再事後找理由解釋；經過這次經驗後，更確立了「先觀察資料特性（樣本數僅 130、類別偏態、特徵區分度）→ 提出假設 → 用正確驗證流程對照」的實驗紀律。
   - 若以目前正在學習的 Python（`scikit-learn` / `imblearn`）重做此題，會改用 `StratifiedKFold` 搭配 `Pipeline`（僅於訓練折處理類別權重或採樣），並比較特徵重要性以確認這組欄位對房貸的真實解釋力。

## 檔案說明

- `dataset_ed.arff`：經 WEKA 前處理後輸出之資料檔（保留原始 filter 標記，可對應上述反思檢視重複樣本現象）。
