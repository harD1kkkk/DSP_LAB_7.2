#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_7.2/Lab_7.2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestHangingAndIsolatedVertices)
        {
            int n = 4;
            int m = 5;

            // Створюємо матрицю і додаємо ребра
            int** adj = createAdjMatrix(n);
            int from[] = { 0, 1, 2, 2, 3 };
            int to[] = { 1, 2, 0, 3, 1 };

            for (int i = 0; i < m; i++) {
                adj[from[i]][to[i]] = 1;
            }

            int* inDeg = new int[n] {0};
            int* outDeg = new int[n] {0};

            // Обчислюємо степені
            calculateDegrees(adj, n, inDeg, outDeg);

            // Перевіряємо висячі та ізольовані вершини
            int hangingCount = 0;
            int isolatedCount = 0;
            for (int i = 0; i < n; i++) {
                int total = inDeg[i] + outDeg[i];
                if (total == 1) hangingCount++;
                if (total == 0) isolatedCount++;
            }

            Assert::AreEqual(0, hangingCount);
            Assert::AreEqual(0, isolatedCount);

            deleteAdjMatrix(adj, n);
            delete[] inDeg;
            delete[] outDeg;
        }
    };
}
