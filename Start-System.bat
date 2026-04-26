@echo off
cd /d "%%~dp0"
echo === Factory IoT System ===
echo.
echo [1/3] Запуск Docker контейнеров...
docker compose up -d
if errorlevel 1 (
  echo.
  echo ОШИБКА: Docker Desktop не запущен!
  echo Запустите Docker Desktop и попробуйте снова.
  pause
  exit /b 
)
echo.
echo [2/3] Ожидание готовности Node-RED (15 сек)...
timeout /t 15 /nobreak >nul
echo.
echo [3/3] Открываю Node-RED в браузере...
start http://localhost:1880
echo.
echo === Система запущена ===
echo Mosquitto:  localhost:1883
echo Node-RED:   http://localhost:1880
echo.
echo Не забудьте запустить Factory I/O и нажать Play (F5)!
echo.
pause
