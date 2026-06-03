# Qt QRunnable Thread Example (Producer / Consumer)

## 📌 Описание проекта

Этот проект демонстрирует работу с многопоточностью в Qt с использованием:

- `QThreadPool`
- `QRunnable`
- сигналов и слотов (`signals/slots`)
- взаимодействия потоков через события Qt

Реализована простая модель:
- **Producer (Widget)** — генерирует события (update)
- **Consumer (Widget)** — реагирует на события и выполняет "работу"

---

## 🧠 Логика работы

### Producer (isSender = true)
- Запускается в пуле потоков
- Генерирует сигнал `started()`
- 10 раз отправляет `update(i)` с задержкой
- Завершает работу сигналом `finished()`

### Consumer (isSender = false)
- Запускается в бесконечном цикле
- Ждёт событий от producer
- Реагирует на:
  - `workStarted()`
  - `workUpdate(int i)`
  - `workFinished()`
- Останавливается при `finished()`

---

## Используемые технологии
- `Qt Core`
- `QCoreApplication`
- `QThreadPool`
- `QRunnable`
- `QThread`
- `QObject signals/slots`

