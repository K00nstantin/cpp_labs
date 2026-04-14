#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Car {
    std::string brand;
    int price;
};

void printFileContents(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        std::cerr << "Не удалось открыть файл: " << path << '\n';
        return;
    }
    std::string line;
    while (std::getline(in, line)) {
        std::cout << line << '\n';
    }
}

bool readCarsFromFile(const std::string& path, std::vector<Car>& cars) {
    std::ifstream in(path);
    if (!in) {
        return false;
    }
    cars.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        const std::string::size_type sep = line.find("|");
        if (sep == std::string::npos) {
            continue;
        }
        Car car;
        car.brand = line.substr(0, sep);
        car.price = std::stoi(line.substr(sep + 1));
        cars.push_back(car);
    }
    return true;
}

void writeCarsToFile(const std::string& path, const std::vector<Car>& cars) {
    std::ofstream out(path);
    if (!out) {
        std::cerr << "Не удалось создать файл: " << path << '\n';
        return;
    }
    for (std::size_t i = 0; i < cars.size(); ++i) {
        out << cars[i].brand << "|" << cars[i].price;
        if (i + 1 < cars.size()) {
            out << '\n';
        }
    }
    out << '\n';
}

void rewriteSortedByPrice(const std::string& inputPath, const std::string& outputPath) {
    std::vector<Car> cars;
    if (!readCarsFromFile(inputPath, cars)) {
        std::cerr << "Не удалось прочитать файл: " << inputPath << '\n';
        return;
    }
    std::sort(cars.begin(), cars.end(), [](const Car& a, const Car& b) { return a.price < b.price; });
    writeCarsToFile(outputPath, cars);
}

int main() {
    const char* originalFile = "cars.txt";
    const char* sortedFile = "cars_by_price.txt";

    std::vector<Car> cars = {
        {"Toyota", 2500},
        {"Lada", 900},
        {"BMW", 5000},
        {"Kia", 2000},
    };

    writeCarsToFile(originalFile, cars);

    std::cout << "Исходный файл \n";
    printFileContents(originalFile);

    rewriteSortedByPrice(originalFile, sortedFile);

    std::cout << "\nОтсортированный файл\n";
    printFileContents(sortedFile);

    return 0;
}
