# Factory IoT Monitor

Система мониторинга и управления производственной линией на базе симулятора **Factory I/O**, MQTT-брокера **Mosquitto** и среды визуального программирования **Node-RED**. Эмуляция датчиков на **ESP32** через **Wokwi**.

## 📐 Архитектура

```
┌──────────────┐       MQTT         ┌──────────────┐    Modbus TCP    ┌──────────────┐
│  ESP32       │ ─────────────────▶ │  Node-RED    │ ───────────────▶ │ Factory I/O  │
│  (Wokwi)     │   factory/...      │  (обработка) │   localhost:502  │  (3D-сцена)  │
└──────────────┘                    └──────────────┘                  └──────────────┘
                                            ▲
                                            │
                                    ┌───────┴───────┐
                                    │  Mosquitto    │
                                    │  :1883 broker │
                                    └───────────────┘
```

**Уровни системы:**

| Уровень | Технология | Назначение |
|---|---|---|
| Датчики | ESP32 + Wokwi | Эмуляция температуры, давления, влажности |
| Транспорт | MQTT (Mosquitto) | Брокер publish/subscribe, порт 1883 |
| Обработка | Node-RED | Преобразование данных и логика управления |
| Интеграция | Modbus TCP | Связь с симулятором, порт 502 |
| Визуализация | Factory I/O | 3D-сцена производственной линии |

## 📦 Структура проекта

```
factory-iot/
├── docker-compose.yml          # Описание контейнеров Mosquitto + Node-RED
├── README.md                   # Этот файл
├── .gitignore
├── Start-System.bat            # Запуск всей системы (опц.)
├── Stop-System.bat             # Остановка
│
├── mosquitto/
│   ├── config/
│   │   └── mosquitto.conf      # Конфиг брокера
│   ├── data/                   # Сохранённые сообщения (не в Git)
│   └── log/                    # Логи (не в Git)
│
├── nodered/
│   └── data/
│       ├── flows.json          # Flow для Node-RED
│       ├── package.json        # Зависимости (палитры)
│       └── settings.js         # Настройки Node-RED
│
└── wokwi/
    └── esp32-sensors/
        └── factoryTIO/         # PlatformIO + Wokwi проект
            ├── src/main.cpp    # Код ESP32
            ├── diagram.json    # Схема подключения
            ├── wokwi.toml      # Конфиг Wokwi-CLI
            └── platformio.ini  # Конфиг PlatformIO
```

## 🚀 Быстрый старт

### Требования

- **Docker Desktop** (для контейнеров)
- **Factory I/O** 2.5+ Ultimate Edition
- **VS Code** + расширения **PlatformIO** и **Wokwi for VS Code** (для эмуляции ESP32)

### Запуск

```bash
git clone https://github.com/entyty1/factory-iot.git
cd factory-iot
docker compose up -d
```

После запуска:
- Node-RED: http://localhost:1880
- Mosquitto: localhost:1883

### Настройка Factory I/O

1. Запустите Factory I/O, загрузите сцену
2. **File → Drivers → Modbus TCP/IP Server**
3. Параметры: порт `502`, Slave ID `1`
4. Привяжите сигналы согласно таблице ниже
5. Нажмите **Play** (F5)

### Настройка Node-RED

При первом запуске:
1. Откройте http://localhost:1880
2. **Меню → Manage palette → Install** → найдите `node-red-contrib-modbus` → Install
3. Импортируйте flow: **Меню → Import → выберите `nodered/data/flows.json`**

## 🔌 Маппинг Modbus

### Coils (дискретные выходы)

| Адрес | Сигнал Factory I/O | Назначение |
|---|---|---|
| Coil 0 | Belt Conveyor (6m) 0 | Конвейер 0 |
| Coil 1 | Belt Conveyor (6m) 1 | Конвейер 1 |
| Coil 2 | Belt Conveyor (6m) 2 | Конвейер 2 |
| Coil 3 | Belt Conveyor (2m) 0 | Короткий конвейер |
| Coil 13 | FACTORY I/O (Run) | Запуск всей сцены |
| Coil 14 | FACTORY I/O (Pause) | Пауза |
| Coil 15 | FACTORY I/O (Reset) | Сброс |

### Holding Registers

| Адрес | Назначение | Масштаб |
|---|---|---|
| HR 0 | Температура печи | значение × 10 (°C) |
| HR 1 | Давление | значение × 100 (бар) |

## 📡 MQTT-топики

| Топик | Направление | Формат |
|---|---|---|
| `factory/kiln/temperature` | от датчиков | `{"kiln_temp_c": 1150, "phase": "firing"}` |
| `factory/hydraulic/pressure` | от датчиков | `{"pressure_bar": 7.5}` |
| `factory/machine/command` | управление | `{"command": "START"}` (START/STOP/PAUSE/RESET) |
| `factory/conveyor/control` | управление | `{"id": 0, "on": true}` (id: 0–3 или "all") |

## 🛠 Локальная эмуляция датчиков (Wokwi)

В папке `wokwi/esp32-sensors/factoryTIO/` лежит проект для локальной симуляции ESP32 с датчиками. Используется PlatformIO + расширение Wokwi for VS Code.

### Запуск симуляции

1. Откройте папку `wokwi/esp32-sensors/factoryTIO/` в VS Code
2. **PlatformIO: Build** (Ctrl+Alt+B) — сборка прошивки
3. **Wokwi: Start Simulator** — запуск симуляции

ESP32 подключится к локальному Mosquitto и начнёт публиковать данные в MQTT-топики.

### Wi-Fi для Wokwi

Симулятор использует виртуальный Wi-Fi `Wokwi-GUEST` (без пароля). В коде:

```cpp
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";
```

## 🐳 Docker — управление

| Действие | Команда |
|---|---|
| Запустить | `docker compose up -d` |
| Остановить | `docker compose stop` |
| Удалить контейнеры | `docker compose down` |
| Логи | `docker compose logs -f` |
| Статус | `docker compose ps` |
| Перезапуск | `docker compose restart` |

## 🌐 Сетевые адреса

| Сервис | Из локальной системы | Из Docker-контейнера |
|---|---|---|
| Mosquitto | `127.0.0.1:1883` | `mosquitto:1883` |
| Factory I/O | `127.0.0.1:502` | `host.docker.internal:502` |
| Node-RED UI | `http://localhost:1880` | — |

## ⚠️ Типичные проблемы

| Проблема | Решение |
|---|---|
| `missing broker configuration` | Пересоздать MQTT-брокер в Node-RED, унифицировать ссылки |
| `Quantity Not Valid` | Добавить `quantity: 1` в payload Modbus-команды |
| Команды не действуют на сцену | Снять Force Values: VIEW → убрать галочку Forced Values |
| Порт 1883 занят | `taskkill /IM mosquitto.exe /F` (если работает старый Mosquitto) |
| Docker не отвечает | Запустить Docker Desktop, дождаться готовности |
| Modbus disconnected | Сцена в Factory I/O должна быть в режиме Play (F5) |

## 📋 Чек-лист перед стартом работы

- [ ] Docker Desktop запущен (иконка кита в трее)
- [ ] `docker compose up -d` выполнен
- [ ] Factory I/O открыт, сцена загружена
- [ ] Драйвер: Modbus TCP/IP Server (не Client)
- [ ] Сцена в Play (F5)
- [ ] Force Values сняты
- [ ] Node-RED доступен на http://localhost:1880
- [ ] Под mqtt-нодами зелёные точки `connected`

## 🔭 Возможные направления развития

- Чтение состояния сцены через Modbus-Flex-Getter (Is Busy, Has Error, счётчики)
- Веб-дашборд node-red-dashboard с графиками температуры/давления
- Сохранение телеметрии в InfluxDB и визуализация в Grafana
- TLS и парольная аутентификация в Mosquitto для production
- Логика предиктивного контроля (автостоп при превышении порогов)

## 📄 Лицензия

MIT
