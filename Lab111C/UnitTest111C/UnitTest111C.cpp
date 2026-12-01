#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include "CppUnitTest.h"
#include <stdio.h>

#define UNIT_TEST
#include "../Lab111C/Lab111C.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab111CTests
{
    TEST_CLASS(CommaDashCTests)
    {
    public:
        TEST_METHOD(TestCountCommaDashInLine)
        {
            Assert::AreEqual(0, CountCommaDashInLine(NULL));
            Assert::AreEqual(0, CountCommaDashInLine(""));
            Assert::AreEqual(0, CountCommaDashInLine("abc, def - ghi"));
            Assert::AreEqual(1, CountCommaDashInLine("word,-next"));
            Assert::AreEqual(3, CountCommaDashInLine(",-test,-,-"));
        }

        TEST_METHOD(TestCountAndHasCommaDashInFile)
        {
            const char* testFile = "test_11_1_c.txt";
            FILE* fout = fopen(testFile, "w");
            Assert::IsNotNull(fout);

            fputs("First line,- continuation\n", fout);
            fputs("Second line with comma, and separate - dash\n", fout);
            fputs(",- and again ,-\n", fout);
            fclose(fout);

            int count = -1;
            int exists = 0;

            Assert::AreEqual(1, CountCommaDashInFile(testFile, &count));
            Assert::AreEqual(3, count);

            Assert::AreEqual(1, HasCommaDashInFile(testFile, &exists));
            Assert::AreEqual(1, exists);

            remove(testFile);
        }

        TEST_METHOD(TestMissingFileReturnsZero)
        {
            int count = 0;
            Assert::AreEqual(0, CountCommaDashInFile("nonexistent_file_11_1_c.txt", &count));
        }
    };
}