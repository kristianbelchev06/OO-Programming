#include "LootBag.h"
#include <cassert>

LootBag::LootBag(int t_slotCount)
    : m_slotCount{ t_slotCount >= 0 && t_slotCount <= MAX_SLOTS
                      ? t_slotCount : 0 },
    m_slots{ m_slotCount > 0 ? new int[m_slotCount] : nullptr }
{
    // Fill the bag with starting values.
    for (int i = 0; i < m_slotCount; i++)
    {
        m_slots[i] = (i + 1) * 10;
    }
}

LootBag::~LootBag()
{
    delete[] m_slots; // Release the owned array.
}

int LootBag::slotCount() const
{
    return m_slotCount;
}

int LootBag::slotValue(int t_index) const
{
    assert(t_index >= 0 && t_index < m_slotCount);

    return m_slots[t_index];
}

bool LootBag::setSlot(int t_index, int t_value)
{
    // Check if the index is valid.
    if (t_index < 0 || t_index >= m_slotCount)
    {
        return false;
    }

    m_slots[t_index] = t_value;

    return true;
}

int const* LootBag::data() const
{
    return m_slots;
}

// Copy constructor.
LootBag::LootBag(LootBag const& t_other)
    : m_slotCount{ t_other.m_slotCount },
    m_slots{ m_slotCount > 0 ? new int[m_slotCount] : nullptr }
{
    // Copy values into separate storage.
    for (int i = 0; i < m_slotCount; i++)
    {
        m_slots[i] = t_other.m_slots[i];
    }
}

// Copy assignment.
LootBag& LootBag::operator=(LootBag const& t_other)
{
    // Check for self-assignment.
    if (this == &t_other)
    {
        return *this;
    }

    // Prepare new storage.
    int* replacement{ t_other.m_slotCount > 0
                         ? new int[t_other.m_slotCount]
                         : nullptr };

    // Copy the values.
    for (int i = 0; i < t_other.m_slotCount; i++)
    {
        replacement[i] = t_other.m_slots[i];
    }

    // Release the old storage.
    delete[] m_slots;

    // Install the new storage.
    m_slots = replacement;
    m_slotCount = t_other.m_slotCount;

    return *this;
}