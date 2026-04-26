@echo off
cd /d "%%~dp0"
echo Остановка Factory IoT...
docker compose stop
echo Контейнеры остановлены. Данные сохранены.
