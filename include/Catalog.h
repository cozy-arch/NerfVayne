#ifndef CATALOG_H
#define CATALOG_H
#include <random>
#include <stdexcept>
#include <vector>

template <typename T>
T clampValue(T value, T minVal, T maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

template <typename T>
class Catalog {
    private:
        std::vector<T> items;
    
    public:
        void add(const T& item) {
            items.push_back(item);
        }
        void clear() {
            items.clear();
        }
        bool empty() const {
            return items.empty();
        }
        size_t size() const {
            return items.size();
        }
        const std::vector<T>& getAll() const {
            return items;
        }
        const T& pickRandom(std::mt19937& rng) const {
            if (items.empty()) {
                throw std::runtime_error("Catalog is empty");
            }
            std::uniform_int_distribution<size_t> dist(0, items.size() - 1);
            return items[dist(rng)];
        }
};
#endif