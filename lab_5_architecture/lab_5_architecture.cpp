//#include <iostream>
//#include <Windows.h>                     
//#include <Windowsx.h>
//#include <vector>
//#include <random>
//#include <thread>
//#include <chrono>
//#include <future>
//#include <queue>
//#include <atomic>
//#include <mutex>
//#include <condition_variable>
//
//const int ARRAY_SIZE = 100000000;
//const int LOWER_BOUND = 10000;
//const int UPPER_BOUND = 100000;
//
//// Функция для генерации массива случайных чисел
//std::vector<int> generateRandomNumbers() {
//    std::vector<int> numbers(ARRAY_SIZE);
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_int_distribution<> dis(LOWER_BOUND, UPPER_BOUND);
//
//    for (auto& number : numbers) {
//        number = dis(gen);
//    }
//
//    return numbers;
//}
//
//// Функция для проверки, является ли число простым
//bool isPrime(int num) {
//    if (num <= 1) return false;
//    if (num == 2 || num == 3) return true;
//    if (num % 2 == 0 || num % 3 == 0) return false;
//
//    for (int i = 5; i * i <= num; i += 6) {
//        if (num % i == 0 || num % (i + 2) == 0)
//            return false;
//    }
//    return true;
//}
//
//// Однопоточный подсчет простых чисел
//int countPrimesSequential(const std::vector<int>& numbers) {
//    int count = 0;
//    for (const auto& num : numbers) {
//        if (isPrime(num)) {
//            count++;
//        }
//    }
//    return count;
//}
//
//// Многопоточный подсчет простых чисел
//std::pair<int, double> countPrimesConcurrent(const std::vector<int>& numbers, int numThreads) {
//    auto start = std::chrono::high_resolution_clock::now();
//
//    std::atomic<int> primeCount(0);
//    std::vector<std::thread> threads;
//    int chunkSize = ARRAY_SIZE / numThreads;
//
//    for (int i = 0; i < numThreads; ++i) {
//        threads.emplace_back([&, i]() {
//            int localCount = 0;
//            int startIdx = i * chunkSize;
//            int endIdx = (i == numThreads - 1) ? ARRAY_SIZE : (i + 1) * chunkSize;
//
//            for (int j = startIdx; j < endIdx; ++j) {
//                if (isPrime(numbers[j])) {
//                    localCount++;
//                }
//            }
//            primeCount.fetch_add(localCount, std::memory_order_relaxed);
//            });
//    }
//
//    for (auto& t : threads) {
//        t.join();
//    }
//
//    auto duration = std::chrono::duration<double, std::milli>(
//        std::chrono::high_resolution_clock::now() - start).count();
//
//    return { primeCount.load(), duration };
//}
//
//// Структура для задания в пуле потоков
//struct Task {
//    std::vector<int>::iterator start;
//    std::vector<int>::iterator end;
//};
//
//// Пул потоков с использованием очереди задач
//class ThreadPool {
//public:
//    ThreadPool(size_t numThreads) : stop(false), primeCount(0) {
//        for (size_t i = 0; i < numThreads; ++i) {
//            workers.emplace_back([this] {
//                while (true) {
//                    Task task;
//                    {
//                        std::unique_lock<std::mutex> lock(queueMutex);
//                        condition.wait(lock, [this] { return stop || !tasks.empty(); });
//                        if (stop && tasks.empty()) return;
//                        task = std::move(tasks.front());
//                        tasks.pop();
//                    }
//                    // Выполняем задачу
//                    int localCount = 0;
//                    for (auto it = task.start; it != task.end; ++it) {
//                        if (isPrime(*it)) {
//                            localCount++;
//                        }
//                    }
//                    primeCount.fetch_add(localCount, std::memory_order_relaxed);
//                }
//                });
//        }
//    }
//
//    // Добавление задачи в пул
//    void enqueue(Task task) {
//        {
//            std::unique_lock<std::mutex> lock(queueMutex);
//            tasks.push(task);
//        }
//        condition.notify_one();
//    }
//
//    // Остановка пула
//    void stopPool() {
//        {
//            std::unique_lock<std::mutex> lock(queueMutex);
//            stop = true;
//        }
//        condition.notify_all();
//        for (std::thread& worker : workers) {
//            worker.join();
//        }
//    }
//
//    // Получение общего количества простых чисел
//    int getCount() {
//        return primeCount.load();
//    }
//
//private:
//    std::vector<std::thread> workers;
//    std::queue<Task> tasks;
//    std::mutex queueMutex;
//    std::condition_variable condition;
//    std::atomic<bool> stop;
//    std::atomic<int> primeCount;
//};
//
//int main() {
//    // Устанавливаем кодировку консоли на UTF-8
//    SetConsoleCP(CP_UTF8);
//    SetConsoleOutputCP(CP_UTF8);
//    std::locale::global(std::locale("ru_RU.UTF-8"));
//    std::wcout.imbue(std::locale());
//
//    // Генерация массива
//    auto numbers = generateRandomNumbers();
//
//    // 1. Однопоточный режим
//    auto start = std::chrono::high_resolution_clock::now();
//    int sequentialCount = countPrimesSequential(numbers);
//    auto end = std::chrono::high_resolution_clock::now();
//    std::chrono::duration<double, std::milli> sequentialDuration = end - start;
//
//    std::wcout << L"Однопоточный режим: " << sequentialCount << L" простых чисел, время: "
//        << sequentialDuration.count() << L" мс" << std::endl;
//
//    // 2. Многопоточный режим
//    int numThreads = std::thread::hardware_concurrency();
//    auto [concurrentCount, concurrentDuration] = countPrimesConcurrent(numbers, numThreads);
//    std::wcout << L"Многопоточный режим: " << concurrentCount << L" простых чисел, время: "
//        << concurrentDuration << L" мс" << std::endl;
//
//    // 3. Пул потоков
//    start = std::chrono::high_resolution_clock::now();
//    ThreadPool pool(numThreads);
//    int chunkSize = ARRAY_SIZE / numThreads;
//    for (int i = 0; i < numThreads; ++i) {
//        Task task = {
//            numbers.begin() + i * chunkSize,
//            (i == numThreads - 1) ? numbers.end() : numbers.begin() + (i + 1) * chunkSize
//        };
//        pool.enqueue(task);
//    }
//    pool.stopPool();
//    end = std::chrono::high_resolution_clock::now();
//    std::chrono::duration<double, std::milli> poolDuration = end - start;
//
//    std::wcout << L"Пул потоков: " << pool.getCount() << L" простых чисел, время: "
//        << poolDuration.count() << L" мс" << std::endl;
//
//    return 0;
//}
#include <iostream>  // Подключение библиотеки для ввода-вывода
#include <Windows.h> // Подключение Windows API
#include <Windowsx.h>
#include <vector>    // Подключение библиотеки для использования стандартного вектора
#include <random>    // Подключение библиотеки для генерации случайных чисел
#include <thread>    // Подключение библиотеки для работы с потоками
#include <chrono>    // Подключение библиотеки для работы со временем
#include <future>    // Подключение библиотеки для работы с будущими значениями
#include <queue>     // Подключение библиотеки для использования очередей
#include <atomic>    // Подключение библиотеки для работы с атомарными типами
#include <mutex>     // Подключение библиотеки для работы с мьютексами
#include <condition_variable> // Подключение библиотеки для переменных условий

const int ARRAY_SIZE = 100000000; // Определение размера массива
const int LOWER_BOUND = 10000;     // Нижняя граница случайных чисел
const int UPPER_BOUND = 100000;    // Верхняя граница случайных чисел

// Функция для генерации массива случайных чисел
std::vector<int> generateRandomNumbers() {
    std::vector<int> numbers(ARRAY_SIZE); // Инициализация вектора
    std::random_device rd;                 // Инициализация генератора случайных чисел
    std::mt19937 gen(rd());                // Мерсеннский твистер для генерации чисел
    std::uniform_int_distribution<> dis(LOWER_BOUND, UPPER_BOUND); // Распределение

    for (auto& number : numbers) {         // Заполнение массива случайными числами
        number = dis(gen);
    }

    return numbers;                        // Возврат сгенерированного вектора
}

// Функция для проверки, является ли число простым
bool isPrime(int num) {
    if (num <= 1) return false;           // Числа <= 1 не являются простыми
    if (num == 2 || num == 3) return true; // 2 и 3 являются простыми числами
    if (num % 2 == 0 || num % 3 == 0) return false; // Избегаем четных чисел

    for (int i = 5; i * i <= num; i += 6) { // Проверка делимости на числа вида 6k ± 1
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;                          // Число простое
}

// Однопоточный подсчет простых чисел
int countPrimesSequential(const std::vector<int>& numbers) {
    int count = 0;                        // Счетчик простых чисел
    for (const auto& num : numbers) {    // Перебор всех чисел в векторе
        if (isPrime(num)) {               // Проверка, является ли число простым
            count++;                      // Увеличение счетчика
        }
    }
    return count;                        // Возврат общего числа простых чисел
}

// Многопоточный подсчет простых чисел
std::pair<int, double> countPrimesConcurrent(const std::vector<int>& numbers, int numThreads) {
    auto start = std::chrono::high_resolution_clock::now(); // Запись времени начала

    std::atomic<int> primeCount(0);          // Атомарный счетчик простых чисел
    std::vector<std::thread> threads;         // Вектор потоков
    int chunkSize = ARRAY_SIZE / numThreads;  // Размер задачи для каждого потока

    for (int i = 0; i < numThreads; ++i) {   // Цикл по количеству потоков
        threads.emplace_back([&, i]() {       // Создание потока
            int localCount = 0;               // Локальный счетчик для потока
            int startIdx = i * chunkSize;    // Начальный индекс
            int endIdx = (i == numThreads - 1) ? ARRAY_SIZE : (i + 1) * chunkSize; // Конечный индекс

            for (int j = startIdx; j < endIdx; ++j) { // Перебор чисел в пределах задачи
                if (isPrime(numbers[j])) {         // Проверка на простоту
                    localCount++;                  // Увеличение локального счетчика
                }
            }
            primeCount.fetch_add(localCount, std::memory_order_relaxed); // Добавление к общему счетчику
            });
    }

    for (auto& t : threads) {            // Ждем завершения всех потоков
        t.join();
    }
    auto duration = std::chrono::duration<double, std::milli>(
            std::chrono::high_resolution_clock::now() - start).count(); // Расчет времени выполнения

    return { primeCount.load(), duration }; // Возврат результата
}

// Структура для задания в пуле потоков
struct Task {
    std::vector<int>::iterator start; // Итератор на начало задачи
    std::vector<int>::iterator end;   // Итератор на конец задачи
};

// Пул потоков с использованием очереди задач
class ThreadPool {
public:
    ThreadPool(size_t numThreads) : stop(false), primeCount(0) { // Конструктор пула потоков
        for (size_t i = 0; i < numThreads; ++i) { // Создание потоков
            workers.emplace_back([this] {
                while (true) {              // Бесконечный цикл для выполнения задач
                    Task task;             // Задача
                    {
                        std::unique_lock<std::mutex> lock(queueMutex); // Блокировка мьютекса
                        condition.wait(lock, [this] { return stop || !tasks.empty(); }); // Ожидание условия
                        if (stop && tasks.empty()) return; // Выход из цикла
                        task = std::move(tasks.front()); // Получение задачи
                        tasks.pop();                   // Удаление задачи из очереди
                    }
                    // Выполняем задачу
                    int localCount = 0;                     // Локальный счетчик
                    for (auto it = task.start; it != task.end; ++it) { // Перебор задания
                        if (isPrime(*it)) {                 // Проверка на простоту
                            localCount++;                   // Увеличение счетчика
                        }
                    }
                    primeCount.fetch_add(localCount, std::memory_order_relaxed); // Обновление общего счетчика
                }
                });
        }
    }

    // Добавление задачи в пул
    void enqueue(Task task) {
        {
            std::unique_lock<std::mutex> lock(queueMutex); // Блокировка очереди
            tasks.push(task); // Добавление задачи в очередь
        }
        condition.notify_one(); // Уведомление одного потока
    }

    // Остановка пула
    void stopPool() {
        {
            std::unique_lock<std::mutex> lock(queueMutex); // Блокировка очереди
            stop = true; // Установка флага остановки
        }
        condition.notify_all(); // Уведомление всех потоков
        for (std::thread& worker : workers) { // Ждем завершения всех потоков
            worker.join();
        }
    }

    // Получение общего количества простых чисел
    int getCount() {
        return primeCount.load(); // Возврат итогового значения
    }

private:
    std::vector<std::thread> workers; // Вектор потоков
    std::queue<Task> tasks; // Очередь задач
    std::mutex queueMutex; // Мьютекс для доступа к очереди
    std::condition_variable condition; // Переменная условия
    std::atomic<bool> stop; // Флаг остановки
    std::atomic<int> primeCount; // Атомарный счетчик простых чисел
};

int main() {
    // Устанавливаем кодировку консоли на UTF-8
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    std::locale::global(std::locale("ru_RU.UTF-8")); // Установка локали
    std::wcout.imbue(std::locale()); // Установка результирующей локали для вывода

    // Генерация массива
    auto numbers = generateRandomNumbers(); // Генерация случайных чисел

    // 1. Однопоточный режим
    auto start = std::chrono::high_resolution_clock::now(); // Запись времени начала
    int sequentialCount = countPrimesSequential(numbers); // Подсчет простых чисел
    auto end = std::chrono::high_resolution_clock::now(); // Запись времени завершения
    std::chrono::duration<double, std::milli> sequentialDuration = end - start; // Расчет времени выполнения

    std::wcout << L"Однопоточный режим: " << sequentialCount << L" простых чисел, время: "
        << sequentialDuration.count() << L" мс" << std::endl; // Вывод результатов
        // 2. Многопоточный режим
    int numThreads = std::thread::hardware_concurrency(); // Получение количества потоков
    auto [concurrentCount, concurrentDuration] = countPrimesConcurrent(numbers, numThreads); // Подсчет в многопоточном режиме
    std::wcout << L"Многопоточный режим: " << concurrentCount << L" простых чисел, время: "
        << concurrentDuration << L" мс" << std::endl; // Вывод результатов

    // 3. Пул потоков
    start = std::chrono::high_resolution_clock::now(); // Запись времени начала
    ThreadPool pool(numThreads); // Создание пула потоков
    int chunkSize = ARRAY_SIZE / numThreads; // Размер задачи для каждого потока
    for (int i = 0; i < numThreads; ++i) { // Цикл по количеству потоков
        Task task = { // Создание задачи
            numbers.begin() + i * chunkSize, // Начало задачи
            (i == numThreads - 1) ? numbers.end() : numbers.begin() + (i + 1) * chunkSize // Конец задачи
        };
        pool.enqueue(task); // Добавление задачи в пул
    }
    pool.stopPool(); // Остановка пула и ожидание завершения
    end = std::chrono::high_resolution_clock::now(); // Запись времени завершения
    std::chrono::duration<double, std::milli> poolDuration = end - start; // Расчет времени выполнения

    std::wcout << L"Пул потоков: " << pool.getCount() << L" простых чисел, время: "
        << poolDuration.count() << L" мс" << std::endl; // Вывод результатов

    return 0; // Завершение программы
}