# Linked List Serializer

Тестовое задание на позицию C++ разработчика.  
Полный текст задания: [TZ.md](TZ.md)

Программа читает текстовое описание двусвязного списка из `inlet.in`, строит список в памяти и сериализует его в бинарный файл `outlet.out`. При запуске автоматически выполняется round-trip проверка корректности сериализации.

## Структура проекта

```
.
├── src/
│   ├── main.cpp
│   ├── model/
│   │   └── list_node.h          # ListNode + ListView
│   ├── input/
│   │   ├── parsed_node.h        # промежуточная запись одного узла
│   │   ├── text_parser.h/.cpp   # чтение inlet.in
│   ├── core/
│   │   └── list_builder.h/.cpp  # построение списка из записей
│   ├── codec/
│   │   ├── binary_format.h      # константы формата
│   │   └── binary_serializer.h/.cpp
│   └── utils/
│       └── list_utils.h/.cpp    # free, collect, compare
├── samples/                     # примеры входных файлов
├── TZ.md                        # текст задания
└── CMakeLists.txt
```

## Сборка

```powershell
cmake -S . -B build
cmake --build build
```

## Запуск

**Важно:** программа ищет `inlet.in` в текущей рабочей директории, а не рядом с `.exe`.   Запускать нужно из корня репозитория, иначе файл не найдется.

```powershell
# Из корня репозитория — дефолт: inlet.in -> outlet.out
cd path/to/test-effective
./build/test_effective.exe

# явные пути
./build/test_effective.exe samples/simple.in my_output.bin
```

## Формат входного файла

Каждая строка — один узел:

```
<data>;<rand_index>
```

- `<data>` — строка до 1000 символов, UTF-8, может содержать `;`
- `<rand_index>` — целое число: индекс узла для `rand` или `-1`

Пример:

```
apple;2
banana;-1
carrot;1
```

## Формат бинарного файла

| Поле        | Тип       | Описание                        |
|-------------|-----------|----------------------------------|
| magic       | `char[4]` | `LST1`                           |
| version     | `uint32`  | `1`                              |
| count       | `uint32`  | число узлов                      |
| — для каждого узла —                                          |
| dataLen     | `uint32`  | длина строки data в байтах       |
| data        | `byte[]`  | байты строки (UTF-8, без `\0`)   |
| randIndex   | `int32`   | индекс rand-узла или `-1`        |

Все числа — little-endian.

## Обработка ошибок

Программа завершается с кодом `1` и сообщением в `stderr` при:

- отсутствии входного файла
- строке без разделителя `;`
- `rand_index` не является числом
- `rand_index` вне диапазона `[0, N-1]`
- превышении лимита узлов (10⁶)
- превышении длины `data` (1000 символов)
- повреждённом бинарном файле (неверный magic/version)
