# Factory IoT Monitor

Система мониторинга производства в Factory I/O через MQTT и Node-RED.

## Архитектура
- **Mosquitto** — MQTT брокер (Docker)
- **Node-RED** — обработка и маршрутизация (Docker)
- **Factory I/O** — 3D симулятор производства (Windows)
- **ESP32 / Wokwi** — эмуляция датчиков (опционально)

## Требования

- Docker Desktop
- Factory I/O 2.5+ с лицензией Ultimate Edition
- Браузер

## Быстрый старт

```bash
git clone https://github.com/USERNAME/factory-iot.git
cd factory-iot
docker compose up -d
```

Откройте http://localhost:1880

## Настройка Factory I/O

1. Загрузите свою сцену
2. **File → Drivers → Modbus TCP/IP Server**, порт 502, Slave ID 1
3. Привяжите сигналы к Coil/Holding Register
4. Нажмите **Play** (F5)

## Маппинг Modbus

| Coil | Сигнал |
|---|---|
| 0-3 | Конвейеры |
| 13 | FACTORY I/O (Run) |
| 14 | FACTORY I/O (Pause) |
| 15 | FACTORY I/O (Reset) |

| Holding Reg | Назначение |
|---|---|
| 0 | Температура печи × 10 |
| 1 | Давление × 100 |

## MQTT-топики

- `factory/kiln/temperature` — данные температуры
- `factory/hydraulic/pressure` — давление
- `factory/machine/command` — команды (START/STOP/PAUSE/RESET)
- `factory/conveyor/control` — управление конвейерами

## Лицензия

MIT


## Минимальный сценарий — каждый раз
1. Запустить Docker Desktop
2. docker compose up -d
3. Запустить Factory I/O, нажать Play
4. Открыть http://localhost:1880 в браузере
5. Работать

Шаг 3 — Полезные команды для отладки
В cmd из папки factory-iot:
cmddocker compose ps              # статус контейнеров
docker compose logs -f         # логи в реальном времени (Ctrl+C для выхода)
docker compose logs mosquitto  # только Mosquitto
docker compose logs nodered    # только Node-RED

docker compose restart         # перезапустить оба
docker compose down            # удалить контейнеры (данные в volumes остаются!)
docker compose up -d           # снова поднять
