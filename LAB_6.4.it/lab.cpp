#include <iostream>
#include <iomanip> 
#include <cmath>   
#include <limits>  

using namespace std;

void FillArray(double* arr, const int size)
{
    cout << "Enter " << size << " real elements for the array:" << endl;
    for (int i = 0; i < size; ++i)
    {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }
}

void PrintArray(const double* arr, const int size)
{
    cout << "[ ";
    cout << fixed << setprecision(2);

    for (int i = 0; i < size; ++i)
    {
        cout << setw(8) << arr[i];
        if (i < size - 1)
        {
            cout << " |";
        }
    }
    cout << " ]" << endl;
}

int CountPositiveElements(const double* arr, const int size)
{
    int count = 0;
    for (int i = 0; i < size; ++i)
    {
        if (arr[i] > 0.0)
        {
            count++;
        }
    }
    return count;
}

int FindLastZeroIndex(const double* arr, const int size)
{
    int lastIndex = -1;
    const double epsilon = numeric_limits<double>::epsilon();

    for (int i = 0; i < size; ++i)
    {
        if (fabs(arr[i]) < epsilon)
        {
            lastIndex = i;
        }
    }
    return lastIndex;
}

double SumAfterLastZero(const double* arr, const int size)
{
    int lastZeroIndex = FindLastZeroIndex(arr, size);

    if (lastZeroIndex == -1 || lastZeroIndex == size - 1)
    {
        return 0.0;
    }

    double sum = 0.0;
    for (int i = lastZeroIndex + 1; i < size; ++i)
    {
        sum += arr[i];
    }
    return sum;
}

void TransformArrayStable(double* arr, const int size)
{
    double* temp = new double[size];
    int tempIndex = 0;

    for (int i = 0; i < size; ++i)
    {
        if (floor(arr[i]) <= 1.0)
        {
            temp[tempIndex] = arr[i];
            tempIndex++;
        }
    }

    for (int i = 0; i < size; ++i)
    {
        if (floor(arr[i]) > 1.0)
        {
            temp[tempIndex] = arr[i];
            tempIndex++;
        }
    }

    for (int i = 0; i < size; ++i)
    {
        arr[i] = temp[i];
    }

    delete[] temp;
}

int main()
{
    int n;
    cout << "Variant 17. Iterative method." << endl;
    cout << "Enter parameter n (size of the dynamic array): ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Error. Array size must be a positive number." << endl;
        return 1;
    }

    double* mainArray = new double[n];

    FillArray(mainArray, n);

    cout << "\nInitial array:" << endl;
    PrintArray(mainArray, n);

    int positiveCount = CountPositiveElements(mainArray, n);
    double sumAfterZero = SumAfterLastZero(mainArray, n);

    cout << "\n--- Calculation Results ---" << endl;
    cout << "1.1. Count of positive elements: " << positiveCount << endl;
    cout << "1.2. Sum of elements after the last zero: " << sumAfterZero << endl;

    TransformArrayStable(mainArray, n);

    cout << "\nModified array (Task 2):" << endl;
    PrintArray(mainArray, n);

    delete[] mainArray;
    mainArray = nullptr;

    return 0;
}