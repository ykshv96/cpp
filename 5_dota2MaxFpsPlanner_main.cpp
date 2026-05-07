#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Option {
    std::string key;
    std::string label;
    std::string launchFlag;
    std::string explanation;
    bool enabled;
};

void printHeader() {
    std::cout << "\n==============================================\n";
    std::cout << " Dota 2 MAX FPS Planner (Thunderobot 911 NX+)\n";
    std::cout << "==============================================\n";
    std::cout << "Цель: стабильный FPS и комфорт в тяжелых файтах.\n";
    std::cout << "Важно: программа генерирует безопасные параметры запуска,\n";
    std::cout << "но 120 FPS не гарантируется без замеров в реальных матчах.\n\n";
}

void printMenu(const std::vector<Option>& options) {
    std::cout << "[Меню профиля] (включено/выключено)\n";
    for (size_t i = 0; i < options.size(); ++i) {
        std::cout << " " << (i + 1) << ") [" << (options[i].enabled ? "ON " : "OFF") << "] "
                  << options[i].label << "\n"
                  << "    " << options[i].explanation << "\n";
    }

    std::cout << "\nКоманды:\n";
    std::cout << "  номер  - переключить опцию\n";
    std::cout << "  p      - показать финальную строку launch options\n";
    std::cout << "  s      - сохранить в файл dota2_launch_options.txt\n";
    std::cout << "  q      - выход\n";
}

std::string buildLaunchOptions(const std::vector<Option>& options, int fpsCap) {
    std::string flags = "+fps_max " + std::to_string(fpsCap);
    for (const auto& o : options) {
        if (o.enabled && !o.launchFlag.empty()) {
            flags += " " + o.launchFlag;
        }
    }
    return flags;
}

int main() {
    std::vector<Option> options = {
        {"novid", "Пропуск интро", "-novid", "Быстрее вход в игру.", true},
        {"high", "Высокий приоритет процесса", "-high", "Дает Dota 2 больше CPU-приоритета.", true},
        {"map", "Предзагрузка карты", "-map dota", "Снижает подлаги в первые минуты.", true},
        {"nojoy", "Отключить джойстик", "-nojoy", "Убирает лишний ввод/службы.", true},
        {"novr", "Отключить VR", "-novr", "Убирает VR-подсистемы.", true},
        {"console", "Включить консоль", "-console", "Нужно для тонкой настройки в игре.", false}
    };

    int fpsCap = 180;
    printHeader();
    std::cout << "Рекомендованный cap для ноутбука: 180 FPS (можно менять).\n";
    std::cout << "Введите желаемый FPS cap (120-300): ";
    int userCap = 0;
    std::cin >> userCap;
    if (userCap >= 120 && userCap <= 300) {
        fpsCap = userCap;
    }

    while (true) {
        std::cout << "\n";
        printMenu(options);
        std::cout << "\nВвод: ";
        std::string cmd;
        std::cin >> cmd;

        if (cmd == "q") {
            break;
        }
        if (cmd == "p") {
            std::cout << "\nLaunch options:\n" << buildLaunchOptions(options, fpsCap) << "\n";
            continue;
        }
        if (cmd == "s") {
            const std::string data = buildLaunchOptions(options, fpsCap);
            std::ofstream out("dota2_launch_options.txt");
            out << data << "\n";
            out.close();
            std::cout << "Сохранено в dota2_launch_options.txt\n";
            continue;
        }

        try {
            const size_t idx = std::stoul(cmd);
            if (idx >= 1 && idx <= options.size()) {
                options[idx - 1].enabled = !options[idx - 1].enabled;
            }
        } catch (...) {
            std::cout << "Неизвестная команда.\n";
        }
    }

    std::cout << "\nИтоговые launch options:\n" << buildLaunchOptions(options, fpsCap) << "\n";
    std::cout << "Удачи и ровного frametime!\n";
    return 0;
}
