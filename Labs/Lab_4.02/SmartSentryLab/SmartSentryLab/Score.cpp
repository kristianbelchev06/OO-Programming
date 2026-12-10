#include "Score.h"

int calculateWeightTotal(
    std::vector<int> const& t_weights, int& t_calls)
{
    t_calls++;
    int total = 0;

    for (int weight : t_weights)
    {
        total += weight;
    }

    return total;
}

long long repeatedScore(
    std::vector<int> const& t_weights, int t_samples,
    int& t_calls)
{
    if (t_samples <= 0)
    {
        return 0;
    }

    long long score = 0;

    for (int i = 0; i < t_samples; i++)
    {
        score += calculateWeightTotal(t_weights, t_calls);
    }

    return score;
}

long long cachedScore(
    std::vector<int> const& t_weights, int t_samples,
    int& t_calls)
{
    if (t_samples <= 0)
    {
        return 0;
    }

    // Calculate the total only once
    int total = calculateWeightTotal(t_weights, t_calls);
    long long score = 0;

    for (int i = 0; i < t_samples; i++)
    {
        score += total;
    }

    return score;
}