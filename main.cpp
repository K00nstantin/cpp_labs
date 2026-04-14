#include <fstream>
#include <iostream>

int main() {
    int n = 0;
    std::cout << "Введите N: ";
    std::cin >> n;

    if (!std::cin || n <= 0) {
        std::cerr << "Ошибка ввода\n";
        return 1;
    }

    const char* inputFileName = "numbers.txt";
    const char* outputFileName = "positive_numbers.txt";

    std::ofstream inputFile(inputFileName);
    if (!inputFile) {
        std::cerr << "Ошибка при создании файла " << inputFileName << '\n';
        return 1;
    }
    int counter = 0;
    std::cout << "Введите " << n << " чисел\n";
    for (int i = 0; i < n; ++i) {
        int value = 0;
        counter++;
        std::cin >> value;
        if (!std::cin) {
            std::cerr << "Ошибка ввода\n";
            return 1;
        }
        inputFile << value;
        if (i + 1 < n) {
            inputFile << ' ';
        }
    }
    
    inputFile << '\n';
    inputFile.close();

    std::ifstream readInputFile(inputFileName);
    if (!readInputFile) {
        std::cerr << "Ошибка при открытии файла " << inputFileName << '\n';
        return 1;
    }

    std::ofstream outputFile(outputFileName);
    if (!outputFile) {
        std::cerr << "Ошибка при создании файла: " << outputFileName << '\n';
        return 1;
    }

    int negativeSum = 0;
    int value = 0;
    while (readInputFile >> value) {
        if (value < 0) {
            negativeSum += value;
        } else if (value > 0) {
            outputFile << value << ' ';
        }
    }

    std::cout << "Сумма отрицательных чисел " << negativeSum << '\n';
    return 0;
}
