# cplus

C++ 練習專案。

## 目錄結構

```
cplus/
├── CMakeLists.txt      # 主要建置設定
├── Makefile            # 備援（尚未安裝 CMake 時可用）
├── src/
│   ├── calculator.cpp  # 簡易計算機 → 執行檔 calculator
│   └── king.cpp        # → 執行檔 king
└── build/              # 建置產物（已在 .gitignore）
```

## 用 CMake 建置（建議）

先安裝一次：

```bash
brew install cmake
```

之後：

```bash
cd cplus
cmake -S . -B build            # 產生建置設定（第一次或改 CMakeLists 後）
cmake --build build            # 編譯
./build/bin/calculator         # 執行
```

## 用 Makefile 建置（備援）

```bash
cd cplus
make                 # 編譯全部
make run-calculator  # 編譯並執行 calculator
make clean           # 清除 build/
```

## 新增一支程式

1. 在 `src/` 放新的 `.cpp`
2. 在 `CMakeLists.txt` 加一行 `add_executable(<名稱> src/<檔名>.cpp)`
3. 重新 `cmake -S . -B build && cmake --build build`

（用 Makefile 的話會自動抓 `src/*.cpp`，不用改設定。）

## VS Code

工作區根目錄的 `.vscode/` 已設定好：

- **Cmd+Shift+B** 執行建置
- **F5** 選 "Debug calculator" / "Debug king" 進行除錯
- IntelliSense 讀 `build/compile_commands.json`，建置一次後就會生效

建議安裝外掛：`ms-vscode.cpptools`、`ms-vscode.cmake-tools`。
