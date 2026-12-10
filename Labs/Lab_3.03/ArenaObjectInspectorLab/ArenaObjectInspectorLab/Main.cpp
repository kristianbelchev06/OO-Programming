#include <iostream>
#include <typeinfo>
#include "ArenaObjects.h"
#include "Inspector.h"

int main()
{
    std::cout << std::boolalpha;
    std::cout << "Arena object inspector\n";

    Guard guard{ 60 };
    EliteGuard elite{ 90, 15 };
    SupplyCrate crate{ 4 };

    ArenaObject const* selected{ &guard };

    // Shared virtual behaviour.
    std::cout << "\nShared behaviour\n";

    selected->report();

    selected = &elite;
    selected->report();

    selected = &crate;
    selected->report();

    // Check Guard-compatible objects.
    std::cout << "\nChecked guard views\n";

    std::cout << "Guard: "
        << readGuardHealth(&guard) << '\n';

    std::cout << "Elite guard: "
        << readGuardHealth(&elite) << '\n';

    std::cout << "Crate: "
        << readGuardHealth(&crate) << '\n';

    std::cout << "None: "
        << readGuardHealth(nullptr) << '\n';

    // Check exact object types.
    std::cout << "\nExact type checks\n";

    std::cout << "Guard is exact Guard: "
        << isExactGuard(&guard) << '\n';

    std::cout << "Elite is exact Guard: "
        << isExactGuard(&elite) << '\n';

    selected = &elite;

    std::cout << "Elite is exact EliteGuard: "
        << (typeid(*selected) == typeid(EliteGuard))
        << '\n';

    std::cout << "Crate is exact Guard: "
        << isExactGuard(&crate) << '\n';

    std::cout << "Pointer is ArenaObject const*: "
        << (typeid(selected) == typeid(ArenaObject const*))
        << '\n';

    // Check reference casts.
    std::cout << "\nReference casts\n";

    std::cout << "Guard reference: "
        << requireGuardHealth(guard) << '\n';

    try
    {
        int health{ requireGuardHealth(crate) };

        std::cout << "Crate reference: "
            << health << '\n';
    }
    catch (std::bad_cast const&)
    {
        std::cout << "Crate reference: not a Guard\n";
    }

    // Create an array of existing objects.
    ArenaObject const* slots[]{ &guard, &elite, &crate, nullptr };

    std::cout << "\nSelection\n";

    std::cout << "Guard-compatible: "
        << countGuardViews(slots, 4) << '\n';

    std::cout << "Exact guards: "
        << countExactGuards(slots, 4) << '\n';

    std::cout << "Empty selection: "
        << countGuardViews(nullptr, 0) << '\n';

    std::cout << "Missing storage: "
        << countExactGuards(nullptr, 1) << '\n';

    return 0;
}