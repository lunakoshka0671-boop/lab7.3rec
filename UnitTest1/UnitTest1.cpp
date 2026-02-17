#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab7.3rec/Source.cpp" // Вкажіть правильний шлях до вашого файлу Source.cpp

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab73RekTests
{
	TEST_CLASS(Lab73RekTests)
	{
	public:

		// Тест для Завдання 1: Добуток елементів у рядках без від'ємних значень
		TEST_METHOD(TestProductOfPositiveRows)
		{
			const int k = 3;
			const int n = 2;
			int** a = new int* [k];
			for (int i = 0; i < k; i++) a[i] = new int[n];

			// Матриця:
			//  2   3  -> Добуток: 6
			// -1   5  -> Містить від'ємне (ігноруємо)
			//  4   2  -> Добуток: 8
			// Очікуваний результат: 6 * 8 = 48
			a[0][0] = 2;  a[0][1] = 3;
			a[1][0] = -1; a[1][1] = 5;
			a[2][0] = 4;  a[2][1] = 2;

			bool foundAny = false;
			int result = ProductOfPositiveRows(a, k, n, 0, foundAny);

			Assert::IsTrue(foundAny);
			Assert::AreEqual(48, result);

			// Очищення пам'яті
			for (int i = 0; i < k; i++) delete[] a[i];
			delete[] a;
		}

		// Тест для Завдання 2: Максимум сум паралельних діагоналей
		TEST_METHOD(TestMaxDiagonalSumRecursive)
		{
			const int k = 3;
			const int n = 3;
			int** a = new int* [k];
			for (int i = 0; i < k; i++) a[i] = new int[n];

			// Матриця:
			//  0  10   0
			//  1   0  20
			//  0   1   0
			// Паралельні діагоналі:
			// Вище головної: {10, 20} сума 30; {0} сума 0
			// Нижче головної: {1, 1} сума 2; {0} сума 0
			// Очікуваний максимум: 30
			a[0][0] = 0; a[0][1] = 10; a[0][2] = 0;
			a[1][0] = 1; a[1][1] = 0;  a[1][2] = 20;
			a[2][0] = 0; a[2][1] = 1;  a[2][2] = 0;

			int maxDiagSum = 0;
			bool isFirst = true;

			// Викликаємо для верхніх і нижніх діагоналей
			FindMaxDiagonalSumRecursive(a, k, n, 1, true, maxDiagSum, isFirst);
			FindMaxDiagonalSumRecursive(a, k, n, 1, false, maxDiagSum, isFirst);

			Assert::AreEqual(30, maxDiagSum);

			for (int i = 0; i < k; i++) delete[] a[i];
			delete[] a;
		}
	};
}
