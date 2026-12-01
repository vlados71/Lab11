#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>

#define UNIT_TEST
#include "../Lab111C++/Lab111C++.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab11_1Tests
{
    TEST_CLASS(CommaDashTests)
    {
    public:
        TEST_METHOD(TestCountCommaDashInLine)
        {
            Assert::AreEqual(0, CountCommaDashInLine(""));
            Assert::AreEqual(0, CountCommaDashInLine("abc, def - ghi"));
            Assert::AreEqual(1, CountCommaDashInLine("word,-next"));
            Assert::AreEqual(3, CountCommaDashInLine(",-test,-,-"));
        }

        TEST_METHOD(TestCountAndHasCommaDashInFile)
        {
            const std::string testFile = "test_11_1.txt";
            {
                std::ofstream fout(testFile);
                fout << "Перший рядок,- продовження\n";
                fout << "Другий рядок без тире, але з комою\n";
                fout << ",- і ще раз ,-\n";
            }

            int count = -1;
            bool exists = false;

            Assert::IsTrue(CountCommaDashInFile(testFile, count));
            Assert::AreEqual(3, count);

            Assert::IsTrue(HasCommaDashInFile(testFile, exists));
            Assert::IsTrue(exists);

            std::remove(testFile.c_str());
        }

        TEST_METHOD(TestMissingFileReturnsFalse)
        {
            int count = 0;
            Assert::IsFalse(CountCommaDashInFile("nonexistent_file_11_1.txt", count));
        }
    };
}