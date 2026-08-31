# MyFirstTest

個人練習用的程式碼倉庫（原資料夾名 `Woody`），收錄 C++、Python 的小程式，以及一份 AI 系統的規劃文件。

## 目錄結構

| 目錄 | 內容 |
|------|------|
| [`cplus/`](cplus/) | C++ 練習專案，含 CMake / Makefile 雙建置方式 |
| [`python/`](python/) | Python 小程式 |
| [`project/`](project/) | 設計與規劃文件 |
| [`.vscode/`](.vscode/) | VS Code 工作區設定（建置、除錯、IntelliSense） |

## cplus — C++ 練習

- `src/calculator.cpp` — 支援 `+ - * /`、括號與正負號的遞迴下降算式計算機（互動式 CLI）
- `src/king.cpp` — 一支印字串的小程式

建置（建議用 CMake）：

```bash
cd cplus
cmake -S . -B build
cmake --build build
./build/bin/calculator
```

備援 Makefile：

```bash
cd cplus
make
make run-calculator
```

詳見 [`cplus/README.md`](cplus/README.md)。

## python — Python 小程式

- `calculator.py` — 用 `ast` 安全解析算式的互動式計算機

```bash
python3 python/calculator.py
```

需求：Python 3.10+（使用 `int | float` 型別語法）。

## project — 規劃文件

- [`AI-銀行客服系統-規劃文件.md`](project/) — 以 LLM 為核心的銀行智能客服系統規劃草案（v0.1），涵蓋目標與 KPI、範圍、架構方向等。

## 授權

個人學習用途，未附授權條款。
