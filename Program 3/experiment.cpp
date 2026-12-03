// experiment.cpp -- measurements for Part C.
//
// Name: Malachi Winder
// SDSU ID: 134145125
//
// Build:  make experiment
// Run:    ./experiment <your SDSU ID>
//
// The program writes four CSV files in the current directory. The headers
// are fixed so the instructor or ISA can re-run your program and compare
// results; do not change them. Fill in each TODO block.

#include <array>
#include <stdexcept>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

#include "HashMap.h"
#include "TreeMap.h"

// ---- Provided helpers: do not modify ----

// These helpers use only the raw output of std::mt19937_64, which the C++
// standard fixes exactly, so results are identical on every compiler and OS.
// (std::uniform_int_distribution and std::shuffle are NOT portable this way.)

// n distinct random lowercase keys of length 8-12, reproducible from seed.
static std::vector<std::string> makeKeys(std::uint64_t seed, std::size_t n) {
    std::mt19937_64 rng(seed);
    std::unordered_set<std::string> seen;
    std::vector<std::string> keys;
    keys.reserve(n);
    while (keys.size() < n) {
        std::string s(static_cast<std::size_t>(8 + rng() % 5), 'a');
        for (char& c : s) c = static_cast<char>('a' + rng() % 26);
        if (seen.insert(s).second) keys.push_back(s);
    }
    return keys;
}

// The integers 0..n-1 in a random order, reproducible from seed (Fisher-Yates).
[[maybe_unused]] static std::vector<int> shuffledInts(std::uint64_t seed, int n) {
    std::vector<int> v(static_cast<std::size_t>(n));
    std::iota(v.begin(), v.end(), 0);
    std::mt19937_64 rng(seed);
    for (std::size_t i = v.size(); i > 1; --i)
        std::swap(v[i - 1], v[rng() % i]);
    return v;
}

// A deliberately weak hash: the sum of the character codes.
[[maybe_unused]] static std::size_t weakHash(const std::string& s) {
    std::size_t h = 0;
    for (unsigned char c : s) h += c;
    return h;
}

// Seconds elapsed while running f().
template <class F>
static double timeIt(F f) {
    auto start = std::chrono::steady_clock::now();
    f();
    auto stop = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(stop - start).count();
}

// ---- Experiments ----

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " <SDSU ID>\n";
        return 1;
    }
    const std::uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const std::size_t N = 200000;
    const std::vector<std::string> keys = makeKeys(seed, N);

    // E1: HashMap growth. Insert all N keys into one HashMap<int>, starting
    // from the default constructor. After every 1000th insert, write one row.
    {
        std::ofstream out("hash_growth.csv");
        out << "n,bucket_count,load_factor,longest_chain\n";
        // TODO

        HashMap<int> map;
        for (std::size_t i = 0; i < N; ++i)
        {
            map.put(keys[i], static_cast<int>(i));
            if ((i + 1) % 1000 == 0)
            {
                out << (i + 1) << ',' << map.bucketCount() << ','
                    << map.loadFactor() << ',' << map.longestChain() << '\n';
            }
        }
        out.close();
    }

    // E2: Hash quality. For both weakHash and HashMap<int>::hashString,
    // place all N keys into 65536 buckets (index = hash % 65536) WITHOUT
    // using the HashMap class, then count how many buckets have each chain
    // length. Write one row per (hash, chain_length) pair that occurs.
    {
        std::ofstream out("hash_quality.csv");
        out << "hash,chain_length,bucket_count\n";   // hash is "weak" or "mine"
        // TODO
        constexpr std::size_t bucketCount = 65536;
        for (int which = 0; which < 2; ++which)
        {
            std::vector<std::size_t> counts(bucketCount, 0);
            for (const auto& key : keys)
            {
                const std::size_t hash = which == 0 ? weakHash(key) : HashMap<int>::hashString(key);
                ++counts[hash % bucketCount];
            }
            const std::size_t maximum = *std::max_element(counts.begin(), counts.end());
            std::vector<std::size_t> histogram(maximum + 1, 0);
            for (std::size_t length : counts)
            {
                ++histogram[length];
            }

            const char* label = which == 0 ? "weak" : "mine";
            for (std::size_t length = 0; length < histogram.size(); ++length)
            {
                if (histogram[length] != 0)
                {
                    out << label << ',' << length << ',' << histogram[length] << '\n';
                }
            }
        }
        out.close();
    }

    // E3: Tree height. For n = 2^10, 2^11, ..., 2^17, build a TreeMap<int,int>
    // from keys 0..n-1 inserted (a) in ascending order and (b) in the order
    // given by shuffledInts(seed, n).
    {
        std::ofstream out("tree_height.csv");
        out << "n,order,height,log2_n,bound_2log2_n_plus_1\n";  // order is "sorted" or "random"
        // TODO
        for (int exponent = 10; exponent <= 17; ++exponent)
        {
            const int n = 1 << exponent;
            const double logN = std::log2(static_cast<double>(n));
            const double bound = 2.0 * std::log2(static_cast<double>(n) + 1.0);
            for (int which = 0; which < 2; ++which)
            {
                TreeMap<int, int> tree;
                if (which == 0)
                {
                    for (int key = 0; key < n; ++key)
                    {
                        tree.put(key, key);
                    }
                }
                else
                {
                    for (int key : shuffledInts(seed, n))
                    {
                        tree.put(key, key);
                    }
                }
                if (tree.size() != static_cast<std::size_t>(n) || tree.height() > bound)
                {
                    throw std::runtime_error("tree height trial failed verification");
                }

                out << n << ',' << (which == 0 ? "sorted" : "random") << ',' << tree.height() << ',' << logN << ',' << bound << '\n';
            }
        }
        out.close();
    }

    // E4: Timing. Using the N string keys, time (a) putting every key and
    // (b) getting every key, for HashMap<int> and TreeMap<std::string,int>.
    // Repeat each measurement 3 times and report the median.
    {
        std::ofstream out("timing.csv");
        out << "structure,operation,n,median_seconds\n";  // structure is "hash" or "tree"; operation is "put" or "get"
        // TODO
        const auto benchmark = [&](auto makeMap) {
            std::array<double, 3> putTimes{};
            std::array<double, 3> getTimes{};
            const auto expectedSum = static_cast<std::uint64_t>(N) * (N - 1) / 2;

            for (std::size_t trial = 0; trial < putTimes.size(); ++trial) {
                auto map = makeMap();

                putTimes[trial] = timeIt([&] {
                    for (std::size_t i = 0; i < N; ++i) {
                        map.put(keys[i], static_cast<int>(i));
                    }
                });

                if (map.size() != N) {
                    throw std::runtime_error("Timing trial lost inserted keys");
                }

                std::uint64_t sum = 0;
                std::size_t missing = 0;
                getTimes[trial] = timeIt([&] {
                    for (const auto& key : keys) {
                        const auto value = map.get(key);
                        if (value.has_value()) {
                            sum += static_cast<std::uint64_t>(*value);
                        } else {
                            ++missing;
                        }
                    }
                });

                if (missing != 0 || sum != expectedSum) {
                    throw std::runtime_error("Timing trial returned incorrect values");
                }
            }

            std::sort(putTimes.begin(), putTimes.end());
            std::sort(getTimes.begin(), getTimes.end());
            return std::array<double, 2>{putTimes[1], getTimes[1]};
        };

        const auto hashTimes = benchmark([] { return HashMap<int>{}; });
        const auto treeTimes = benchmark([] { return TreeMap<std::string, int>{}; });

        out << "hash,put," << N << ',' << hashTimes[0] << '\n';
        out << "hash,get," << N << ',' << hashTimes[1] << '\n';
        out << "tree,put," << N << ',' << treeTimes[0] << '\n';
        out << "tree,get," << N << ',' << treeTimes[1] << '\n';
        out.close();
    }

    std::cout << "Wrote hash_growth.csv, hash_quality.csv, tree_height.csv, timing.csv\n";
    return 0;
}
