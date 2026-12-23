using System.Text;

Console.OutputEncoding = Encoding.UTF8;

while (true)
{
    Console.Clear();
    Console.WriteLine("=================================");
    Console.WriteLine("   Focus Timer (C# / Pomodoro)   ");
    Console.WriteLine("=================================");
    Console.WriteLine();
    Console.WriteLine("[1] Фокус 25 минут");
    Console.WriteLine("[2] Короткий перерыв 5 минут");
    Console.WriteLine("[3] Длинный перерыв 15 минут");
    Console.WriteLine("[4] Свой таймер (минуты)");
    Console.WriteLine("[0] Выход");
    Console.WriteLine();
    Console.Write("Выбор: ");

    var choice = (Console.ReadLine() ?? "").Trim();
    if (choice == "0") break;

    int minutes = choice switch
    {
        "1" => 25,
        "2" => 5,
        "3" => 15,
        "4" => AskMinutes(),
        _ => -1
    };

    if (minutes <= 0)
    {
        Console.WriteLine("Неверный выбор. Нажмите Enter...");
        Console.ReadLine();
        continue;
    }

    string label = choice switch
    {
        "1" => "Фокус",
        "2" => "Перерыв",
        "3" => "Перерыв",
        "4" => "Таймер",
        _ => "Таймер"
    };

    RunTimer(label, TimeSpan.FromMinutes(minutes));

    Console.WriteLine();
    Console.WriteLine("Готово! Нажмите Enter, чтобы вернуться в меню...");
    Console.ReadLine();
}

static int AskMinutes()
{
    Console.Write("Введите минуты: ");
    var raw = (Console.ReadLine() ?? "").Trim().Replace(',', '.');
    if (double.TryParse(raw, System.Globalization.NumberStyles.Float, System.Globalization.CultureInfo.InvariantCulture, out var value) && value > 0 && value <= 600)
    {
        return (int)Math.Round(value);
    }
    if (int.TryParse(raw, out var mins) && mins > 0 && mins <= 600) return mins;
    return -1;
}

static void RunTimer(string label, TimeSpan duration)
{
    var end = DateTime.Now + duration;
    Console.WriteLine();
    Console.WriteLine($"{label}: {duration.TotalMinutes:0} мин. Старт! (Ctrl+C для выхода)");
    Console.WriteLine();

    while (true)
    {
        var left = end - DateTime.Now;
        if (left <= TimeSpan.Zero) break;

        string text = $"{label} | Осталось: {left.Minutes:00}:{left.Seconds:00}";
        Console.Write("\r" + text.PadRight(50));
        Thread.Sleep(1000);
    }

    Console.Write("\r" + $"{label} | Осталось: 00:00".PadRight(50));
    Console.WriteLine();
    Console.WriteLine();

    // Beep a few times (works on Windows; on other OS may be silent)
    for (int i = 0; i < 3; i++)
    {
        try { Console.Beep(); } catch { Console.Write("\a"); }
        Thread.Sleep(250);
    }

    Console.WriteLine($"✅ {label} завершён!");
}
