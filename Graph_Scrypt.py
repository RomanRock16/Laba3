import csv
import matplotlib.pyplot as plt

sizes = []
bubble_times = []
heap_times = []

with open("benchmark.csv", encoding = "utf-8") as f:
    reader = csv.reader(f)
    next(reader)
    for row in reader:
        sizes.append(int(row[0]))
        bubble_times.append(float(row[1]))
        heap_times.append(float(row[2]))

plt.plot(sizes, bubble_times, marker='o', label='Пузырьковая сортировка')
plt.plot(sizes, heap_times, marker='o', label='Пирамидальная сортировка')

plt.xlabel("Размер дека")
plt.ylabel("Время сортировки (сек)")
plt.title("График работы сортировок")
plt.yscale("log")
plt.grid(True)
plt.legend()

plt.savefig("graph.png", dpi = 300)
plt.show()