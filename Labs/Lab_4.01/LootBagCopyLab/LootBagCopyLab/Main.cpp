#include "LootBag.h"
#include <iostream>

// Change a copy without changing the original.
int previewFirst(LootBag t_bag)
{
    t_bag.setSlot(0, 99);

    return t_bag.slotValue(0);
}

int main()
{
    std::cout << std::boolalpha;
    std::cout << "Loot bag copy lab\n";

    // Basic bag.
    {
        LootBag bag{ 3 };

        std::cout << "\nBasic bag\n";
        std::cout << "Count: " << bag.slotCount() << '\n';
        std::cout << "First: " << bag.slotValue(0) << '\n';
        std::cout << "Last: " << bag.slotValue(2) << '\n';

        bool changed{ bag.setSlot(1, 45) };

        std::cout << "Middle changed: " << changed << '\n';
        std::cout << "Middle: " << bag.slotValue(1) << '\n';
    }

    // Deep assignment.
    {
        LootBag source{ 3 };
        source.setSlot(0, 77);

        LootBag target{ 1 };
        target = source;
        target.setSlot(0, 9);

        std::cout << "\nDeep assignment\n";
        std::cout << "Source: " << source.slotValue(0) << '\n';
        std::cout << "Target: " << target.slotValue(0) << '\n';

        std::cout << "Independent storage: "
            << (source.data() != target.data()) << '\n';

        // Self-assignment through a pointer.
        LootBag* alias{ &target };
        target = *alias;

        std::cout << "\nSelf-assignment\n";
        std::cout << "Target still: "
            << target.slotValue(0) << '\n';
    }

    // Copy construction.
    {
        LootBag source{ 2 };
        LootBag copied = source;

        copied.setSlot(1, 5);

        std::cout << "\nCopy construction\n";

        std::cout << "Source middle: "
            << source.slotValue(1) << '\n';

        std::cout << "Copy middle: "
            << copied.slotValue(1) << '\n';

        std::cout << "Independent storage: "
            << (source.data() != copied.data()) << '\n';
    }

    // Chained assignment.
    {
        LootBag a{ 1 };
        LootBag b{ 2 };
        LootBag c{ 3 };

        c.setSlot(0, 88);

        a = b = c;

        std::cout << "\nChained assignment\n";
        std::cout << "A first: " << a.slotValue(0) << '\n';
        std::cout << "B first: " << b.slotValue(0) << '\n';
        std::cout << "C first: " << c.slotValue(0) << '\n';

        bool independent{
            a.data() != b.data() &&
            a.data() != c.data() &&
            b.data() != c.data()
        };

        std::cout << "All independent: "
            << independent << '\n';
    }

    // Empty bag.
    {
        LootBag empty{ 0 };

        std::cout << "\nEmpty bag\n";
        std::cout << "Count: " << empty.slotCount() << '\n';

        std::cout << "No allocation: "
            << (empty.data() == nullptr) << '\n';
    }

    // Pass a bag by value.
    {
        LootBag original{ 1 };
        original.setSlot(0, 7);

        std::cout << "\nBy-value preview\n";

        std::cout << "Preview: "
            << previewFirst(original) << '\n';

        std::cout << "Original: "
            << original.slotValue(0) << '\n';
    }

    return 0;
}