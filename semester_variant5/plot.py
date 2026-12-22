"""Строит пять PNG по результатам расчёта варианта 5. Нужен Pillow."""
import csv
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

BASE = Path(__file__).resolve().parent
OUT = BASE / "graphs"
OUT.mkdir(exist_ok=True)
FONT_PATH = Path("C:/Windows/Fonts/arial.ttf")
FONT_BOLD_PATH = Path("C:/Windows/Fonts/arialbd.ttf")


def font(size, bold=False):
    path = FONT_BOLD_PATH if bold else FONT_PATH
    return ImageFont.truetype(str(path), size)


def read(name):
    with (BASE / name).open(encoding="utf-8", newline="") as stream:
        return [{key: float(value) for key, value in row.items()}
                for row in csv.DictReader(stream)]


SERIES = [
    ("Минимум топлива", read("mc21_min_fuel.csv"), "#155e38"),
    ("Минимум времени", read("mc21_min_time.csv"), "#e84d96"),
]


def draw_chart(draw, box, title, xlabel, ylabel, xkey, ykey):
    left, top, right, bottom = box
    margin_left, margin_right, margin_top, margin_bottom = 90, 30, 70, 85
    x0, x1 = left + margin_left, right - margin_right
    y0, y1 = top + margin_top, bottom - margin_bottom
    xvalues = [p[xkey] for _, rows, _ in SERIES for p in rows]
    yvalues = [p[ykey] for _, rows, _ in SERIES for p in rows]
    xmin, xmax = min(xvalues), max(xvalues)
    ymin, ymax = min(yvalues), max(yvalues)
    dx = max(1.0, xmax - xmin)
    dy = max(1.0, ymax - ymin)
    xmin = 0.0 if xkey in {"time_s", "distance_m"} else xmin - 0.03 * dx
    xmax += 0.03 * dx
    ymin = 0.0 if ykey in {"alpha_deg", "fuel_kg", "altitude_m"} else ymin - 0.05 * dy
    ymax += 0.05 * dy

    def pos(p):
        x = x0 + (p[xkey] - xmin) / (xmax - xmin) * (x1 - x0)
        y = y1 - (p[ykey] - ymin) / (ymax - ymin) * (y1 - y0)
        return round(x), round(y)

    draw.text(((left + right) / 2, top + 15), title, font=font(25, True),
              fill="#171717", anchor="mt")
    for i in range(6):
        x = x0 + (x1 - x0) * i / 5
        y = y1 - (y1 - y0) * i / 5
        draw.line((x, y0, x, y1), fill="#d0d0d0", width=1)
        draw.line((x0, y, x1, y), fill="#d0d0d0", width=1)
        xv = xmin + (xmax - xmin) * i / 5
        yv = ymin + (ymax - ymin) * i / 5
        draw.text((x, y1 + 13), f"{xv:.0f}", font=font(15), fill="#333", anchor="mt")
        draw.text((x0 - 12, y), f"{yv:.0f}", font=font(15), fill="#333", anchor="rm")
    draw.rectangle((x0, y0, x1, y1), outline="#333", width=2)
    draw.text(((x0 + x1) / 2, bottom - 30), xlabel, font=font(18),
              fill="#222", anchor="mm")
    draw.text((left + 14, (y0 + y1) / 2), ylabel, font=font(17),
              fill="#222", anchor="lm")
    for name, rows, color in SERIES:
        points = [pos(p) for p in rows]
        draw.line(points, fill=color, width=5 if name == "Минимум топлива" else 2,
                  joint="curve")
        step = max(1, len(points) // 14)
        for x, y in points[::step]:
            draw.ellipse((x - 3, y - 3, x + 3, y + 3), fill=color)
    legend_y = y0 + 15
    for name, _, color in SERIES:
        draw.line((x1 - 225, legend_y, x1 - 195, legend_y), fill=color, width=5)
        draw.text((x1 - 188, legend_y), name, font=font(16),
                  fill="#222", anchor="lm")
        legend_y += 27


CHARTS = [
    ("variant5_alpha.png", "Угол атаки по времени", "Время, с",
     "Угол, °", "time_s", "alpha_deg"),
    ("variant5_altitude.png", "Высота по дальности", "Дальность, м",
     "Высота, м", "distance_m", "altitude_m"),
    ("variant5_fuel.png", "Расход топлива по дальности", "Дальность, м",
     "Топливо, кг", "distance_m", "fuel_kg"),
    ("variant5_vh.png", "Траектория: скорость и высота", "Скорость, км/ч",
     "Высота, м", "velocity_kmh", "altitude_m"),
]

for name, title, xlabel, ylabel, xkey, ykey in CHARTS:
    canvas = Image.new("RGB", (1100, 680), "white")
    draw_chart(ImageDraw.Draw(canvas), (0, 0, 1100, 680),
               title, xlabel, ylabel, xkey, ykey)
    canvas.save(OUT / name)

canvas = Image.new("RGB", (1800, 1250), "white")
draw = ImageDraw.Draw(canvas)
draw.text((900, 12), "МС-21 — семестровое ДЗ, вариант 5",
          font=font(31, True), fill="#171717", anchor="mt")
for index, (_, title, xlabel, ylabel, xkey, ykey) in enumerate(CHARTS):
    col, row = index % 2, index // 2
    box = (col * 900, 55 + row * 595, (col + 1) * 900, 650 + row * 595)
    draw_chart(draw, box, title, xlabel, ylabel, xkey, ykey)
canvas.save(OUT / "variant5_plots.png")
print("Создано 5 графиков в папке graphs")
