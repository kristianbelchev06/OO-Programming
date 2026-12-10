// Write your own implementation for the published practical specification.

#include "Dispatch.h"
#include <iostream>
#include <fstream>
#include <string>
#include <limits>

int main()
{
    Dispatch::printHeading();

    std::string depotName;
    int requestedUnits = 0;

    // Read the full depot name.
    std::cout << "Enter depot name: ";

    if (!std::getline(std::cin, depotName))
    {
        std::cerr << "Error: Unable to read depot name.\n";
        return 1;
    }

    // Repeat until a valid request is entered.
    while (true)
    {
        std::cout << "Enter requested units (0-60): ";

        if (!(std::cin >> requestedUnits))
        {
            if (std::cin.eof() || std::cin.bad())
            {
                std::cerr << "Error: Input unavailable.\n";
                return 1;
            }

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        // Discard the remaining characters.
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        if (requestedUnits >= 0 && requestedUnits <= 60)
        {
            break;
        }

        std::cout << "Request must be between 0 and 60.\n";
    }

    // Open the batch file.
    std::ifstream file("batches.txt");

    if (!file.is_open())
    {
        std::cerr << "Error: Unable to open batches.txt.\n";
        return 1;
    }

    int batchCount = 0;
    int totalStock = 0;
    int lowBatchCount = 0;
    int batchValue = 0;

    // Read and validate all batches.
    while (true)
    {
        file >> std::ws;

        if (file.bad())
        {
            std::cerr << "Error: File read failure.\n";
            return 1;
        }

        if (file.eof())
        {
            break;
        }

        if (!(file >> batchValue))
        {
            if (file.bad())
            {
                std::cerr << "Error: File read failure.\n";
            }
            else
            {
                std::cerr << "Error: Invalid batch data.\n";
            }

            return 1;
        }

        if (batchValue < 0 || batchValue > 40)
        {
            std::cerr << "Error: Invalid batch data (range).\n";
            return 1;
        }

        batchCount++;

        if (batchCount > 12)
        {
            std::cerr << "Error: Invalid batch data (count).\n";
            return 1;
        }

        totalStock += batchValue;

        if (batchValue < 10)
        {
            lowBatchCount++;
        }
    }

    if (batchCount == 0)
    {
        std::cerr << "Error: No batch entries found.\n";
        return 1;
    }

    // Dispatch only the available stock.
    int dispatchedUnits = requestedUnits;

    if (dispatchedUnits > totalStock)
    {
        dispatchedUnits = totalStock;
    }

    int availableStock = totalStock;
    int dispatchCount = 0;

    // Select and update the available stock.
    int* selectedQuantity = &availableStock;

    *selectedQuantity -= dispatchedUnits;

    // Retarget the pointer to the dispatch counter.
    selectedQuantity = &dispatchCount;

    if (dispatchedUnits > 0)
    {
        (*selectedQuantity)++;
    }

    // Reset the pointer safely.
    selectedQuantity = nullptr;

    // Display the final report.
    std::cout << "\nDispatch Report\n";
    std::cout << "---------------\n";
    std::cout << "Depot: " << depotName << '\n';
    std::cout << "Batches: " << batchCount << '\n';
    std::cout << "Low batches: " << lowBatchCount << '\n';
    std::cout << "Original stock: " << totalStock << '\n';
    std::cout << "Requested units: " << requestedUnits << '\n';
    std::cout << "Dispatched units: " << dispatchedUnits << '\n';
    std::cout << "Remaining stock: " << availableStock << '\n';
    std::cout << "Dispatch count: " << dispatchCount << '\n';

    // Check the pointer before dereferencing.
    if (selectedQuantity == nullptr)
    {
        std::cout << "No quantity selected.\n";
    }
    else
    {
        std::cout << *selectedQuantity << '\n';
    }

    return 0;
}