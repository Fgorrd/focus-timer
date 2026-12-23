# Focus Timer (C# + C++)

> Маленький консольный Pomodoro/таймер фокуса на двух языках: **C#** и **C++**. С удобным меню, без лишних зависимостей.

![C#](https://img.shields.io/badge/C%23-.NET-512BD4?style=flat-square)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square)
![Platform](https://img.shields.io/badge/платформа-Windows%20%7C%20Linux%20%7C%20macOS-333?style=flat-square)
![License](https://img.shields.io/badge/license-MIT-green?style=flat-square)

Небольшой учебный/полезный проект: один и тот же мини-проект реализован на **C#** и **C++**.  
Удобно, когда нужно быстро запустить фокус-сессию (Pomodoro) прямо в терминале.

## Возможности

- ✅ Удобное текстовое меню (без команд)
- ✅ Пресеты: 25 / 5 / 15 минут
- ✅ Свой таймер (в минутах)
- ✅ Обратный отсчёт в консоли
- ✅ Звуковой сигнал по завершении
- ✅ Две реализации: `csharp/` и `cpp/`

## Структура проекта

```text
focus-timer/
├── csharp/   # версия на C# (.NET console app)
├── cpp/      # версия на C++ (один файл main.cpp)
├── README.md
└── LICENSE
```

---

## Быстрый старт (Windows)

### Вариант 1: C# версия
1. Установите **.NET SDK** (если ещё не установлен): https://dotnet.microsoft.com/download
2. Откройте папку `csharp`
3. Запустите `Run-FocusTimer.bat` (двойной клик)

Или через терминал:
```bash
cd csharp
dotnet run
```

### Вариант 2: C++ версия
Нужен компилятор C++ (например **MinGW-w64 g++** или Visual Studio).

**Если установлен g++:**
- Откройте папку `cpp`
- Запустите `Build-And-Run.bat`

Или вручную:
```bash
cd cpp
g++ -std=c++17 -O2 -o focus_timer.exe main.cpp
./focus_timer.exe
```

**Visual Studio (cl.exe):**
```bat
cl /EHsc /std:c++17 /O2 main.cpp
main.exe
```

---

## Как пользоваться

После запуска появится меню:

```text
[1] Фокус 25 минут
[2] Короткий перерыв 5 минут
[3] Длинный перерыв 15 минут
[4] Свой таймер (минуты)
[0] Выход
```

Выберите пункт, нажмите Enter — таймер начнёт обратный отсчёт.  
По завершении программа подаст сигнал.

## Зачем этот проект

- Мини-проект для портфолио на C# и C++
- Практика работы с консольным UI, таймером, вводом/выводом
- Полезная маленькая утилита “на каждый день”

## Идеи для улучшения

- Сохранение статистики сессий в файл
- Авто-цикл Pomodoro (фокус → перерыв → фокус)
- Уведомления системы
- Настройки по умолчанию

## Лицензия

[MIT](LICENSE)
## Скачать EXE (Windows)

Если не хотите собирать проект вручную, можно взять готовые `.exe` из **GitHub Actions (Artifacts)** или из **Releases** (когда опубликован релиз).

### Вариант A: через GitHub Actions (самый простой без релиза)
1. Откройте вкладку **Actions** в репозитории
2. Выберите workflow **Build EXE**
3. Нажмите **Run workflow** (или откройте последний успешный запуск)
4. Скачайте artifact **`focus-timer-windows-exe`**
5. Внутри будут файлы:
   - `FocusTimer-CSharp-win-x64.exe`
   - `FocusTimer-CPP-win-x64.exe`

> GitHub Actions собирает Windows EXE автоматически (C# через .NET publish, C++ через MSVC).
