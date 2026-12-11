#ifndef CACHE_H
#define CACHE_H

#include <vector>
#include <set>

class Cache {

    private:
        struct Frame {
            bool valid = false;
            bool dirty = false;
            int tag = 0;
            int last_used = 0;   // timestamp for LRU
        };

        // 4 sets of 2 ways
        Frame frames[4][2];

        // the imaginary fully associative cache (8 frames, LRU)
        std::vector<int> fa_block;
        std::vector<int> fa_time;

        // every block that has ever been touched (for compulsory)
        std::set<int> touched;

        int clock = 0;

    public:
        int accesses = 0, misses = 0, compulsory = 0, capacity = 0, conflict = 0, writebacks = 0;

        // returns the number of extra frozen cycles (0 on a hit)
        int access(int addr, bool is_store);
};

#endif