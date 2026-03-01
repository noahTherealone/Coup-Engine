#include <random>
#include <vector>
#include <algorithm>

class RNG {
    std::mt19937 gen;
    static RNG rng;
    RNG() : gen(std::random_device{}()) {}
    
public:
    static int random(int a, int b) {
        return std::uniform_int_distribution<int>(a, b-1)(rng.gen);
    }

    static int random(int m) {
        return random(0, m);
    }

    template<typename T>
    static void shuffle(std::vector<T>& v) {
        std::shuffle(v.begin(), v.end(), rng.gen);
    }
};