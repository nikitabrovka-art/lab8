#include "pch.h"
#include "CppUnitTest.h"

#include "../main-project/conference_program.h"
#include "../main-project/processing.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace unittestproject
{
	conference_report* build_report(int start_hours, int start_minutes, int end_hours, int end_minutes)
	{
		conference_report* report = new conference_report;
		report->start.hour = start_hours;
		report->start.minute = start_minutes;
		report->end.hour = end_hours;
		report->end.minute = end_minutes;
		return report;
	}

	void delete_reports(conference_report* array[], int size)
	{
		for (int i = 0; i < size; i++)
		{
			delete array[i];
		}
	}

	TEST_CLASS(unittestproject)
	{
	public:
		TEST_METHOD(TestMethod1)
		{
			conference_report* reports[3];
			reports[0] = build_report(9, 0, 9, 25);
			reports[1] = build_report(10, 10, 10, 50);
			reports[2] = build_report(11, 5, 11, 20);
			Assert::AreEqual(40, process(reports, 3));
			delete_reports(reports, 3);
		}

		TEST_METHOD(TestMethod2)
		{
			conference_report* reports[3];
			reports[0] = build_report(9, 45, 10, 15);
			reports[1] = build_report(11, 50, 12, 35);
			reports[2] = build_report(14, 40, 15, 0);
			Assert::AreEqual(45, process(reports, 3));
			delete_reports(reports, 3);
		}

		TEST_METHOD(TestMethod3)
		{
			conference_report* reports[3];
			reports[0] = build_report(10, 0, 11, 15);
			reports[1] = build_report(12, 30, 14, 10);
			reports[2] = build_report(15, 0, 16, 0);
			Assert::AreEqual(100, process(reports, 3));
			delete_reports(reports, 3);
		}

		TEST_METHOD(TestMethod4)
		{
			conference_report* reports[3];
			reports[0] = build_report(9, 0, 9, 45);
			reports[1] = build_report(10, 0, 10, 20);
			reports[2] = build_report(13, 30, 14, 15);
			Assert::AreEqual(45, process(reports, 3));
			delete_reports(reports, 3);
		}

		TEST_METHOD(TestMethod5)
		{
			conference_report* reports[1];
			reports[0] = build_report(16, 10, 16, 55);
			Assert::AreEqual(45, process(reports, 1));
			delete_reports(reports, 1);
		}
	};
}