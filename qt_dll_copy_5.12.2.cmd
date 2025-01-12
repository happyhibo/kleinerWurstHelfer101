
::%1 = Pfad zur Applikation EXE-Datei z.B.: "D:\Projekte\QT\kleinerWurstHelfer-0.99\x64\Debug\kleinerWurstHelfer.exe"
set QTPATH=D:\Projekte\QT\QT\5.15.2\msvc2019_64\bin

%QTPATH%\windeployqt.exe --no-quick-import --no-translations --no-system-d3d-compiler --compiler-runtime %1