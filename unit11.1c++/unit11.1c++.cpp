#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>

#define UNIT_TEST
#include "../lab11.1C++/lab11.1C++.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace Lab111CPPTests
{
    TEST_CLASS(FindThirdCommaCPPTests)
    {
    public:
        TEST_METHOD(TestThirdCommaAcrossMultipleLines)
        {
            const char* testFile = "test_cpp_multiline.txt";
            {
                ofstream fout(testFile);
                Assert::IsTrue(fout.is_open());
                fout << "жаба, крокодил\n";       // 1-ша кома: рядок 1, позиція 5
                fout << "черепаха ящірка\n";      // 0 ком
                fout << "ставок, річка, океан\n"; // 2-га кома (3, 7), 3-тя кома (3, 14)
            }

            int i = 0, j = 0;
            bool found = FindThirdCommaCPP(testFile, i, j);
            remove(testFile);

            Assert::IsTrue(found);
            Assert::AreEqual(3, i);
            Assert::AreEqual(14, j);
        }

        TEST_METHOD(TestThirdCommaOnFirstLine)
        {
            const char* testFile = "test_cpp_singleline.txt";
            {
                ofstream fout(testFile);
                Assert::IsTrue(fout.is_open());
                fout << "12,34,56,78"; // коми на позиціях 3, 6, 9
            }

            int i = 0, j = 0;
            bool found = FindThirdCommaCPP(testFile, i, j);
            remove(testFile);

            Assert::IsTrue(found);
            Assert::AreEqual(1, i);
            Assert::AreEqual(9, j);
        }

        TEST_METHOD(TestFewerThanThreeCommas)
        {
            const char* testFile = "test_cpp_notenough.txt";
            {
                ofstream fout(testFile);
                Assert::IsTrue(fout.is_open());
                fout << "Лише, дві, коми";
            }

            int i = 0, j = 0;
            bool found = FindThirdCommaCPP(testFile, i, j);
            remove(testFile);

            Assert::IsFalse(found);
        }

        TEST_METHOD(TestMissingFileReturnsFalse)
        {
            int i = 0, j = 0;
            bool found = FindThirdCommaCPP("non_existent_file_12345.txt", i, j);
            Assert::IsFalse(found);
        }
    };
}