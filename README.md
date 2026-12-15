# OpenCV 幾何形狀辨識與尺寸估算

從單張影像找出物件輪廓，用已知寬度的參考物換算長寬（cm）與面積（cm²）。不帶參數時，程式會產生黑底白色方塊與圓形，可直接試跑。

## 建置與執行

需要 CMake 3.15 以上、C++14 編譯器、具視窗支援的 OpenCV 4 C++ 開發套件。從專案根目錄執行以下命令。

~~~sh
cmake -S . -B build
cmake --build build --config Release
~~~

Windows 使用 Visual Studio 產生器時執行下列命令。請將 OpenCV 的 DLL 目錄加入 PATH。若找不到套件，請在第一條命令加上 -DOpenCV_DIR="包含 OpenCVConfig.cmake 的目錄"。

~~~powershell
.\build\Release\measure.exe
.\build\Release\measure.exe "photo.jpg"
~~~

使用單一組態產生器時執行 ./build/measure。視窗中拖曳滑鼠左鍵可選取區域，按任意鍵結束。終端機的 length 為區域內非零邊緣像素數除以比例尺，不能當作精確周長。

## 如何拍攝與解讀

1. 俯拍同一平面上彼此分離的物件，在左上方放一個邊長 2 cm 的正方形。程式按外接框的 x + 1000 × y 排序，以第一個輪廓面積至少 1000 px² 的物件校正。
2. 程式依序進行灰階化、高斯模糊、Canny 邊緣偵測與閉運算，再以最小面積旋轉矩形估算尺寸。內建示範的方塊應約為 2 × 2 cm，圓直徑約 4.4 cm。
3. 多邊形近似後，3 個頂點歸為三角形，4 至 10 個歸為矩形，更多則歸為圓形。這個簡化規則可能誤判其他多邊形。透視、陰影與邊緣厚度也會影響結果。

參考文獻見 [Reference.txt](Reference.txt)。
