#include "Runner.h"
#include "Abilities.h"

int activateReady(GameAbility const* const* t_abilities,
    int t_count)
{
    // Check if the count is valid.
    if (t_count < 0 || t_count > 4)
    {
        return -1;
    }

    // Return 0 for an empty array.
    if (t_count == 0)
    {
        return 0;
    }

    // Check if the array exists.
    if (t_abilities == nullptr)
    {
        return -1;
    }

    int activated{ 0 };

    for (int i = 0; i < t_count; i++)
    {
        // Skip empty slots.
        if (t_abilities[i] == nullptr)
        {
            continue;
        }

        // Activate abilities with positive power.
        if (t_abilities[i]->power() > 0)
        {
            t_abilities[i]->activate();
            activated++;
        }
    }

    return activated;
}