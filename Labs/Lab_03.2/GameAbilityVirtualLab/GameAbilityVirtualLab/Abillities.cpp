#include "Abilities.h"
#include <iostream>

GameAbility::GameAbility(int t_power)
    : m_power(t_power)
{}

int GameAbility::power() const
{
    return m_power;
}

ShieldAbility::ShieldAbility(int t_power)
    : GameAbility(t_power)
{}

void ShieldAbility::activate() const
{
    std::cout << "Shield power: " << power() << std::endl;
}

HealAbility::HealAbility(int t_power)
    : GameAbility(t_power)
{}

void HealAbility::activate() const
{
    std::cout << "Healing points: " << power() << std::endl;
}

GameAbility::~GameAbility()
{
    std::cout << "- GameAbility" << std::endl;
}

HealAbility::~HealAbility()
{
    std::cout << "- HealAbility" << std::endl;
}