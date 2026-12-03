/*
	Lerman, Josh (Team Leader)
	Craft, Mike // Member 2
	Nguyen, David // Member 3

	Fall 2026
	CS A250 - C++ 2

	Capstone Lab: Transcripts
*/

#include "CourseList.h"
#include "StudentList.h"
#include "InputHandler.h"
#include "OutputHandler.h"
#include "Interface.h"

#include <string>
#include <iomanip>
#include <iostream>

using namespace std;

// Database
const string STUDENT_DATA = "student_data.txt";

int main()
{
	CourseList courseList;
	StudentList studentList;
	double tuitionRate = 0.0;

	readData(STUDENT_DATA, studentList, courseList, tuitionRate);

	if (studentList.getNoOfStudents() == 0)
	{
		cerr << " => There are no students in the list."
			<< "\n => Please contact your administrator."
			<< endl;
	}
	else
	{
		cout << fixed << showpoint << setprecision(2);
		runInterface(courseList, studentList, tuitionRate);
	}

	cout << endl;
	system("Pause");
	return 0;
}
