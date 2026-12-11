#include "../include/cache.h"

int Cache::access(int addr, bool is_store) {

    clock++;
    accesses++;

    // split the address
    int block = addr / 16;       // tag and set index together
    int set = block % 4;
    int tag = block / 4;

    // fully associative cache goes first, it sees every access (hit or miss)
    // we need to know if it would have hit BEFORE we update it
    bool fa_hit = false;
    for (std::size_t i = 0; i < fa_block.size(); i++) {
        if (fa_block[i] == block) {
            fa_hit = true;
            fa_time[i] = clock;
            break;
        }
    }

    if (!fa_hit) {
        if (fa_block.size() < 8) {
            fa_block.push_back(block);
            fa_time.push_back(clock);
        } else {
            // full so replace the least recently used one
            std::size_t lru = 0;
            for (std::size_t i = 1; i < fa_block.size(); i++) {
                if (fa_time[i] < fa_time[lru]) lru = i;
            }
            fa_block[lru] = block;
            fa_time[lru] = clock;
        }
    }

    // real cache lookup, hit if a valid way has a matching tag
    for (int way = 0; way < 2; way++) {
        Frame& f = frames[set][way];
        if (f.valid && f.tag == tag) {
            f.last_used = clock;
            if (is_store) f.dirty = true;
            touched.insert(block);
            return 0;
        }
    }

    // miss
    misses++;

    // classify, touched has to be checked before we insert this block
    if (touched.count(block) == 0) {
        compulsory++;
    } else if (!fa_hit) {
        capacity++;
    } else {
        conflict++;
    }
    touched.insert(block);

    // pick a victim, an invalid way first and if not then the LRU one
    int victim = -1;
    for (int way = 0; way < 2; way++) {
        if (!frames[set][way].valid) {
            victim = way;
            break;
        }
    }
    if (victim == -1) {
        victim = (frames[set][0].last_used <= frames[set][1].last_used) ? 0 : 1;
    }

    Frame& v = frames[set][victim];
    int extra = 4;

    // dirty victim has to be written back first
    if (v.valid && v.dirty) {
        writebacks++;
        extra = 8;
    }

    // bring in the new block (write allocate so stores do this too)
    v.valid = true;
    v.tag = tag;
    v.dirty = is_store;
    v.last_used = clock;

    return extra;
}