# Практические задания по C++

Каждая тема находится в отдельной папке:

- `seminar2` — первые 10 задач;
- `seminar3` — 15 задач по векторам и алгоритмам;
- `seminar4` — 11 задач по классам;
- `seminar5` — задача о жизненном цикле объекта;
- `seminar6` — 10 задач на работу с файлами;
- `semester_variant5` — основное семестровое ДЗ, вариант 5 (МС-21).

Программы поясняют результаты на русском языке. Все задачи собираются из корня репозитория:

Чтобы собрать всё сразу:

```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

Семестровый контроль: `semester_variant5/DZ.cpp` сравнивает 32 режима полёта и создаёт временные CSV с точками лучших траекторий. `semester_variant5/plot.py` читает их и сохраняет пять графиков в `semester_variant5/graphs`. Для построения графиков нужен Python с библиотекой Pillow (`python -m pip install Pillow`). Запускайте программу из папки `semester_variant5`:

```powershell
g++ -std=c++17 DZ.cpp -o DZ.exe
.\DZ.exe
python plot.py
```
