#include "pch.h"
#include "CppUnitTest.h"
#include "../LAB_6.4.it/lab.cpp" 
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(LogicTests)
    {
    private:
        void AssertArraysAreEqual(const double* expected, const double* actual, int size)
        {
            for (int i = 0; i < size; ++i)
            {
                Assert::AreEqual(expected[i], actual[i], tolerance, (L"Mismatch at index " + std::to_wstring(i)).c_str());
            }
        }

        const double tolerance = 0.0001;

    public:

        TEST_METHOD(TestCountPositive)
        {
            double arr1[] = { 1.5, 2.0, 3.7 };
            Assert::AreEqual(3, CountPositiveElements(arr1, 3));

            double arr2[] = { -1.0, -2.0, -3.0 };
            Assert::AreEqual(0, CountPositiveElements(arr2, 3));

            double arr3[] = { 1.0, -2.0, 0.0, 5.5 };
            Assert::AreEqual(2, CountPositiveElements(arr3, 4));

            double* arr4 = nullptr;
            Assert::AreEqual(0, CountPositiveElements(arr4, 0));
        }

        TEST_METHOD(TestSumAfterLastZero)
        {
            double arr1[] = { 1.0, 2.0, 0.0, 3.0, 4.0 };
            Assert::AreEqual(7.0, SumAfterLastZero(arr1, 5), tolerance);

            double arr2[] = { 1.0, 0.0, 2.0, 0.0, 5.0 };
            Assert::AreEqual(5.0, SumAfterLastZero(arr2, 5), tolerance);

            double arr3[] = { 1.0, 2.0, 3.0 };
            Assert::AreEqual(0.0, SumAfterLastZero(arr3, 3), tolerance);

            double arr4[] = { 1.0, 2.0, 0.0 };
            Assert::AreEqual(0.0, SumAfterLastZero(arr4, 3), tolerance);
        }

        TEST_METHOD(TestTransformArrayStable)
        {
            double arr1[] = { 5.5, 1.2, -3.0, 0.0, 2.1, -0.5, 1.9, 4.0 };
            double expected1[] = { 1.2, -3.0, 0.0, -0.5, 1.9, 5.5, 2.1, 4.0 };
            TransformArrayStable(arr1, 8);
            AssertArraysAreEqual(expected1, arr1, 8);

            double arr2[] = { 0.5, 1.0, -2.0, -10.5, 1.99 };
            double expected2[] = { 0.5, 1.0, -2.0, -10.5, 1.99 };
            TransformArrayStable(arr2, 5);
            AssertArraysAreEqual(expected2, arr2, 5);

            double arr3[] = { 2.0, 3.0, 4.0, 100.1 };
            double expected3[] = { 2.0, 3.0, 4.0, 100.1 };
            TransformArrayStable(arr3, 4);
            AssertArraysAreEqual(expected3, arr3, 4);
        }
    };
}