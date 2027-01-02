#include "screens/app/Ranking.h"

#include <cstdio>

using namespace mealkit;

static int failures = 0;
#define CHECK(c) ((c) ? void() : (void)(std::printf("FAIL %s (%s:%d)\n", #c, __FILE__, __LINE__), ++failures))

int main() {
    std::array<u32, session::kMaxPlayers> score{}, order{};
    screens::ResultsVm vm;

    // One player, who won: first place and "Winner"
    screens::rankResults(score, 1, false, false, order, vm);
    CHECK(vm.rowsCount == 1 && vm.rows[0].winner && vm.rows[0].ranked && vm.rows[0].rank == 1);

    // A lost co-op round played alone: no winner and no place
    screens::rankResults(score, 1, false, true, order, vm);
    CHECK(vm.rowsCount == 1 && !vm.rows[0].winner && !vm.rows[0].ranked);

    // Best first, equal scores share a place; lost, the order and the scores stay
    score[0] = 1, score[1] = 3, score[2] = 3;
    screens::rankResults(score, 3, false, false, order, vm);
    CHECK(order[0] == 1 && order[1] == 2 && order[2] == 0);
    CHECK(vm.rows[0].winner && vm.rows[1].winner && !vm.rows[2].winner && vm.rows[2].rank == 3 && vm.rows[2].score == 1);
    screens::rankResults(score, 3, false, true, order, vm);
    CHECK(order[0] == 1 && vm.rows[0].score == 3);
    for (u32 i = 0; i < 3; ++i) CHECK(!vm.rows[i].winner && !vm.rows[i].ranked);

    screens::rankResults(score, 3, true, false, order, vm); // lowest first
    CHECK(order[0] == 0 && vm.rows[0].winner && !vm.rows[1].winner);

    if (!failures) std::printf("screens_tests passed\n");
    return failures ? 1 : 0;
}
