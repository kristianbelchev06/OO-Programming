#pragma once
#include <vector>

int calculateWeightTotal(
    std::vector<int> const& t_weights, int& t_calls);

long long repeatedScore(
    std::vector<int> const& t_weights, int t_samples,
    int& t_calls);

long long cachedScore(
    std::vector<int> const& t_weights, int t_samples,
    int& t_calls);
