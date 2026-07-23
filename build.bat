@echo off
echo Building Student Management System (C++17)...
g++ -std=c++17 -Wall -Wextra main.cpp Person.cpp Student.cpp StudentLinkedList.cpp StudentBST.cpp AdmissionQueue.cpp UndoStack.cpp Utils.cpp StudentManagementSystem.cpp -o sms_app.exe
if %ERRORLEVEL% EQU 0 (
    echo [✓] Build Successful! Executable created: sms_app.exe
) else (
    echo [!] Build Failed with error code %ERRORLEVEL%
)
