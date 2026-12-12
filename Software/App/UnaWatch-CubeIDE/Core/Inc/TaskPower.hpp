#pragma once
#include <cstdint>

namespace TaskPower {
struct Owner {
    const void* handle;
    uint64_t app;
    char role;
};

struct Row {
    uint64_t cycles;
    uint64_t app;
    uint32_t number;
    uint32_t dispatches;
    char name[16];
    char role;
};

struct Window {
    Row rows[64];
    uint32_t dropped;
};

// Single-core: only the scheduler touches active counters. The logger swaps
// banks with scheduling excluded and drains the old bank outside the lock.
struct Counter {
    Window banks[2];
    Owner owners[32];
    Window* active;
    Row* running;
    uint32_t start;

    void bind(const void* handle, uint64_t app, char role)
    {
        for (auto& o : owners) {
            if (o.handle == handle) {
                o = app ? Owner{handle, app, role} : Owner{};
                return;
            }
        }
        if (app) {
            for (auto& o : owners) {
                if (!o.handle) {
                    o = {handle, app, role};
                    return;
                }
            }
        }
    }

    void enter(uint32_t number, const char* name, const void* handle, uint32_t now)
    {
        if (!active) return;
        start = now;
        for (unsigned i = 0; i < 64; ++i) {
            auto& r = active->rows[(number + i) % 64];
            if (!r.dispatches) {
                r.number = number;
                r.role = 'K';
                for (const auto& o : owners) {
                    if (o.handle == handle) {
                        r.app = o.app;
                        r.role = o.role;
                        break;
                    }
                }
                for (unsigned j = 0; j < 15 && name[j]; ++j) {
                    const char c = name[j];
                    r.name[j] = c < ' ' || c == ',' || c == '"' || c > '~' ? '_' : c;
                }
            }
            if (r.number == number) {
                ++r.dispatches;
                running = &r;
                return;
            }
        }
        ++active->dropped;
    }

    void leave(uint32_t now)
    {
        if (running) running->cycles += uint32_t(now - start);
        running = nullptr;
    }

    Window* rotate(uint32_t now, bool stop)
    {
        leave(now);
        auto* old = active;
        active = stop ? nullptr : (old == banks ? banks + 1 : banks);
        return old;
    }
};

extern Counter counter;
}
