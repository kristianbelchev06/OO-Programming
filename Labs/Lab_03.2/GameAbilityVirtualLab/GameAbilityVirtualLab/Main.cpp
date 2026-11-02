#include <iostream>
#include "Abilities.h"
#include "Runner.h"

int main()
{
    std::cout << "Game ability lab\n";

    {
        ShieldAbility shield(20);
        HealAbility heal(15);
        GameAbility const& view(shield);

        // Virtual calls
        std::cout << "\nVirtual calls\n";

        std::cout << "Direct: ";
        shield.activate();

        std::cout << "Base view: ";
        view.activate();

        std::cout << "Second type: ";
        heal.activate();

        // Ability runner
        GameAbility const* abilities[]{ &shield, nullptr, &heal };

        int activated(activateReady(abilities, 3));

        std::cout << "\nAbility runner\n";
        std::cout << "Shield power: " << shield.power() << "\n";
        std::cout << "Healing points: " << heal.power() << "\n";
        std::cout << "Activated: " << activated << "\n";
        std::cout << "Powers: " << shield.power() << " " << heal.power() << "\n";

        // Boundary checks
        std::cout << "\nBoundary checks\n";
        std::cout << "Empty: " << activateReady(nullptr, 0) << "\n";
        std::cout << "Missing array: " << activateReady(nullptr, 1) << "\n";

        // Owned action
        std::cout << "\nOwned action\n";

        GameAbility* pOwned(new HealAbility(7));

        pOwned->activate();

        delete pOwned;

        pOwned = nullptr;

        std::cout << "\nLeaving scope\n";
    }

    return 0;
}