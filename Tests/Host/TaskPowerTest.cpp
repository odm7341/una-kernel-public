#include "TaskPower.hpp"
#include <cassert>
#include <cstring>

int main()
{
    TaskPower::Counter p{};
    int handle = 0;
    p.bind(&handle, 0x123456789abcdef0ULL, 'S');
    p.enter(1, "off", &handle, 0);
    assert(!p.rotate(42, false));
    p.enter(1, "Task,Srv", &handle, 0xfffffff0);
    p.leave(16);
    p.enter(1, "Task,Srv", &handle, 40);
    p.leave(60);
    p.bind(&handle, 0, 0);
    p.enter(65, "new", &handle, 70);
    auto* window = p.rotate(80, false);
    auto& srv = window->rows[1];
    assert(srv.app == 0x123456789abcdef0ULL && srv.role == 'S');
    assert(!std::strcmp(srv.name, "Task_Srv"));
    assert(srv.cycles == 52 && srv.dispatches == 2);
    assert(window->rows[2].cycles == 10 && !window->rows[2].app);
    for (unsigned i = 0; i < 65; ++i) {
        p.enter(i, "worker", &handle, 0);
        p.leave(4);
    }
    assert(srv.cycles == 52);
    auto* full = p.rotate(5, true);
    assert(full->dropped == 1 && full->rows[0].cycles == 4);
    assert(!p.active);
}
