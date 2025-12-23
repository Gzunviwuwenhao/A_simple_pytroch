@echo off
setlocal enabledelayedexpansion

echo ================================================
echo 合并所有CPP源文件
echo ================================================

set "PROJECT_ROOT=F:\vscode\umat_cpp_tensor"
set "OUTPUT_FILE=%PROJECT_ROOT%\source\source.cpp"

echo 输出文件: %OUTPUT_FILE%

:: 清空输出文件
echo. > "%OUTPUT_FILE%"

:: 添加allocator.cpp内容
echo 添加 allocator.cpp...
type "%PROJECT_ROOT%\src\utils\src\allocator.cpp" >> "%OUTPUT_FILE%"
echo 添加 shape.cpp...
type "%PROJECT_ROOT%\src\tensor\src\shape.cpp" >> "%OUTPUT_FILE%"
echo 添加 storage.cpp...
type "%PROJECT_ROOT%\src\tensor\src\storage.cpp" >> "%OUTPUT_FILE%"
echo 添加 tensor_impl.cpp...
type "%PROJECT_ROOT%\src\tensor\src\tensor_impl.cpp" >> "%OUTPUT_FILE%"
echo 添加 tensor.cpp...
type "%PROJECT_ROOT%\src\tensor\src\tensor.cpp" >> "%OUTPUT_FILE%"
echo 添加 umat_impl.cpp...
type "%PROJECT_ROOT%\src\umat\src\umat_impl.cpp" >> "%OUTPUT_FILE%"
:: 添加umat.cpp内容
echo 添加 umat.cpp...
type "%PROJECT_ROOT%\src\umat\src\umat.cpp" >> "%OUTPUT_FILE%"

echo.
echo ================================================
echo CPP源文件合并完成
echo 输出文件: %OUTPUT_FILE%
echo ================================================

:: 显示文件大小
for %%F in ("%OUTPUT_FILE%") do (
    echo 合并文件大小: %%~zF 字节
)

endlocal
