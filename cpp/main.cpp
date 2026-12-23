#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <iomanip>
#include <cctype>

#ifdef _WIN32
#include <windows.h>
#endif

static void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

static void beepDone() {
#ifdef _WIN32
    for (int i = 0; i < 3; ++i) {
        Beep(900, 180);
        Sleep(120);
    }
#else
    for (int i = 0; i < 3; ++i) {
        std::cout << '\a' << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
#endif
}

static int askMinutes() {
    std::cout << "Введите минуты: ";
    std::string s;
    std::getline(std::cin, s);
    if (s.empty()) std::getline(std::cin, s);
    try {
        double v = std::stod(s);
        if (v > 0 && v <= 600) return static_cast<int>(v + 0.5);
    } catch (...) {}
    return -1;
}

static void runTimer(const std::string& label, int minutes) {
    using namespace std::chrono;
    auto total = seconds(minutes * 60);
    auto end = steady_clock::now() + total;

    std::cout << "\n" << label << ": " << minutes << " мин. Старт! (Ctrl+C для выхода)\n\n";
    while (true) {
        auto now = steady_clock::now();
        if (now >= end) break;
        auto left = duration_cast<seconds>(end - now).count();
        int m = static_cast<int>(left / 60);
        int sec = static_cast<int>(left % 60);
        std::cout << "\r" << label << " | Осталось: "
                  << std::setw(2) << std::setfill('0') << m << ":"
                  << std::setw(2) << std::setfill('0') << sec << "        " << std::flush;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    std::cout << "\r" << label << " | Осталось: 00:00        \n\n";
    beepDone();
    std::cout << "Готово: " << label << " завершён!\n";
}

int main() {
#ifdef _WIN32
    // enable UTF-8 output where possible
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    while (true) {
        clearScreen();
        std::cout << "=================================\n";
        std::cout << "   Focus Timer (C++ / Pomodoro)  \n";
        std::cout << "=================================\n\n";
        std::cout << "[1] Фокус 25 минут\n";
        std::cout << "[2] Короткий перерыв 5 минут\n";
        std::cout << "[3] Длинный перерыв 15 минут\n";
        std::cout << "[4] Свой таймер (минуты)\n";
        std::cout << "[0] Выход\n\n";
        std::cout << "Выбор: ";

        std::string choice;
        std::getline(std::cin, choice);
        if (choice.empty()) std::getline(std::cin, choice);
        if (!choice.empty() && choice.back() == '\r') choice.pop_back();

        if (choice == "0") break;

        int minutes = -1;
        std::string label = "Таймер";
        if (choice == "1") { minutes = 25; label = "Фокус"; }
        else if (choice == "2") { minutes = 5; label = "Перерыв"; }
        else if (choice == "3") { minutes = 15; label = "Перерыв"; }
        else if (choice == "4") { minutes = askMinutes(); label = "Таймер"; }

        if (minutes <= 0) {
            std::cout << "Неверный выбор. Нажмите Enter...";
            std::string tmp; std::getline(std::cin, tmp);
            continue;
        }

        runTimer(label, minutes);
        std::cout << "\nНажмите Enter, чтобы вернуться в меню...";
        std::string tmp;
        std::getline(std::cin, tmp);
    }

    return 0;
}
