#include "Bot.h"
#include "Score.h"
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

std::unique_ptr<Bot> makeBot(int t_id)
{
    return std::make_unique<Bot>(t_id);
}

int main()
{
    std::cout << std::boolalpha;
    std::cout << "Sentry ownership lab\n";

    // Exclusive ownership
    {
        std::cout << "\nExclusive ownership\n";

        auto first = makeBot(7);
        Bot* borrowed = first.get();

        auto second = std::move(first);

        std::cout << "First empty: "
            << (first == nullptr) << "\n";

        std::cout << "Same bot: "
            << (second.get() == borrowed) << "\n";

        std::vector<std::unique_ptr<Bot>> squad;

        squad.push_back(std::move(second));

        std::cout << "Squad bot: "
            << squad[0]->id() << "\n";

        squad.clear();
        borrowed = nullptr;
    }

    // Shared ownership
    {
        std::cout << "\nShared ownership\n";

        auto world = std::make_shared<Bot>(20);
        std::shared_ptr<Bot> hud{ world };

        std::cout << "Owners after HUD: "
            << world.use_count() << "\n";

        world.reset();

        std::cout << "Owners after reset: "
            << hud.use_count() << "\n";

        std::cout << "HUD bot: "
            << hud->id() << "\n";

        hud.reset();
    }

    // Weak partner
    {
        std::cout << "\nWeak partner\n";

        auto first = std::make_shared<Bot>(31);
        auto second = std::make_shared<Bot>(32);

        first->setPartner(second);
        second->setPartner(first);

        std::cout << "Partner before reset: "
            << first->partnerId() << "\n";

        second.reset();

        std::cout << "Partner after reset: "
            << first->partnerId() << "\n";

        first.reset();
    }

    // Cache check
    {
        std::cout << "\nCache check\n";

        std::vector<int> weights{ 2, 4, 6 };
        int samples = 4;

        int repeatedCalls = 0;
        int cachedCalls = 0;

        long long repeated =
            repeatedScore(weights, samples, repeatedCalls);

        long long cached =
            cachedScore(weights, samples, cachedCalls);

        std::cout << "Repeated score: "
            << repeated << "\n";

        std::cout << "Cached score: "
            << cached << "\n";

        std::cout << "Repeated calls: "
            << repeatedCalls << "\n";

        std::cout << "Cached calls: "
            << cachedCalls << "\n";

        std::cout << "Same result: "
            << (repeated == cached) << "\n";
    }

    return 0;
}