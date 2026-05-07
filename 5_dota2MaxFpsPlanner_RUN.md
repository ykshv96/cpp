# Как запустить и проверить (без разгона CPU/GPU)

## 1) Сборка
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic 5_dota2MaxFpsPlanner_main.cpp -o dota2_maxfps_planner
```

## 2) Запуск
```bash
./dota2_maxfps_planner
```

## 3) Проверка
1. Введи FPS cap (например, `180`).
2. Нажми `p` — увидишь итоговую строку launch options.
3. Понажимай `1..6` — статусы ON/OFF должны переключаться.
4. Нажми `s` — создастся `dota2_launch_options.txt`.
5. Скопируй строку в Steam → Dota 2 → Properties → Launch Options.

## 4) Базовый профиль без разгона
- Питание Windows: **Best performance**.
- NVIDIA per-app (`dota2.exe`): **Prefer maximum performance**.
- В игре: Fullscreen Exclusive, VSync OFF, тени/эффекты низко, Reflex ON(+Boost если доступно).
- Контроль: средний FPS + **1% low** (цель для комфорта: `>=90`).

## 5) Важно
- Это **безопасный** профиль без OC/UV.
- 120 FPS в тяжёлых файтах зависит от сцены, патча, температур и драйвера.
