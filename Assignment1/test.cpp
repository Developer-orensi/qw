#define CATCH_CONFIG_MAIN  // This tells Catch to provide a main() - only do this in one cpp file
#include "catch.hpp"
#include "main.hpp"

std::streambuf* intercept_stdout(std::ostringstream& oss) {
    return std::cout.rdbuf(oss.rdbuf());
}

void restore_stdout(std::streambuf* old_buf) {
    std::cout.rdbuf(old_buf);
}

static int allocation_count = 0;
static bool is_counting_allocation = false;

void* operator new(size_t size) {
    if (is_counting_allocation) allocation_count++;
    if (void* p = std::malloc(size)) return p;
    throw std::bad_alloc();
}

void operator delete(void* ptr) noexcept {
    if (is_counting_allocation) allocation_count--;
    std::free(ptr);
}

void operator delete(void* ptr, size_t) noexcept {
    if (is_counting_allocation) allocation_count--;
    std::free(ptr);
}

void* operator new[](size_t size) {
    if (is_counting_allocation) allocation_count++;
    if (void* p = std::malloc(size)) return p;
    throw std::bad_alloc();
}

void operator delete[](void* ptr) noexcept {
    if (is_counting_allocation) allocation_count--;
    std::free(ptr);
}

void operator delete[](void* ptr, size_t) noexcept {
    if (is_counting_allocation) allocation_count--;
    std::free(ptr);
}

void start_counting_allocation(bool reset = false) {
    if (reset) allocation_count = 0;
    is_counting_allocation = true;
}

void stop_counting_allocation() {
    is_counting_allocation = false;
}

TEST_CASE("test1") {
    std::ostringstream oss;
    auto old_buf = intercept_stdout(oss);

    start_counting_allocation(true);

    {
        auto dungeon = Dungeon();

        dungeon.SpawnMonster(new Goblin(new Weapon("Short Sword", 5)));
        dungeon.SpawnMonster(new Goblin(new Weapon("Dagger", 10)));

        stop_counting_allocation();
        dungeon.TriggerAllAttacks();
        start_counting_allocation();
    }

    stop_counting_allocation();

    restore_stdout(old_buf);

    WARN("OUTPUT : \n" + oss.str());

    CAPTURE(allocation_count);
    if (oss.str() != "Goblin attacks with Short Sword (5 damage)\nGoblin attacks with Dagger (10 damage)\n") {
        FAIL("Invalid output");
    }

    if (allocation_count > 0) {
        FAIL("Memory leak");
    }
}

TEST_CASE("test2") {
    std::ostringstream oss;
    auto old_buf = intercept_stdout(oss);

    start_counting_allocation(true);

    {
        auto dungeon = Dungeon();

        dungeon.SpawnMonster(new Goblin(new Weapon("Long Sword", 15)));
        dungeon.SpawnMonster(new Dragon(100));
        dungeon.SpawnMonster(new Dragon(200));

        stop_counting_allocation();
        dungeon.TriggerAllAttacks();
        start_counting_allocation();
    }

    stop_counting_allocation();

    restore_stdout(old_buf);

    WARN("OUTPUT : \n" + oss.str());

    CAPTURE(allocation_count);
    if (oss.str() != "Goblin attacks with Long Sword (15 damage)\nDragon attacks with 100 mana\nDragon attacks with 200 mana\n") {
        FAIL("Invalid output");
    }

    if (allocation_count > 0) {
        FAIL("Memory leak");
    }
}