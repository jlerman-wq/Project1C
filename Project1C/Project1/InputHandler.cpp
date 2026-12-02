/*
	Lerman, Josh (Team Leader)
	Craft, Mike // Member 2
	Nguyen, David // Member 3

	Fall 2026
	CS A250 - C++ 2

	Capstone Lab: Transcripts
*/

#include "InputHandler.h"

#include "Course.h"
#include "Student.h"

#include <string>
#include <map>

using namespace std;

void createLists(ifstream& infile,	
	StudentList& studentList, CourseList& courseList,
	double& tuitionRate)
{
	tuitionRate = TUITION_RATE;

	string firstName,
		lastName;
	int id = 0,
		noOfCourses = 0;
	char isPaid = 'N';
	bool isTuitionPaid = false;

	string coursePrefix;
	int courseNumber = 0,
		units = 0;
	char grade = 'I';

	Course courseTemp;
	

	infile >> id;

	while (id != 0)
	{
		//*********************************************************
		// Write your implementation here.
		//*********************************************************
		string firstName, lastName;
		infile >> firstName >> lastName >> isPaid >> noOfCourses;

		bool isTuitionPaid = (isPaid == 'Y');

		multimap<Course, char> coursesCompleted;

		int courseNumber = 0;
		int units = 0;
		char grade = 'F';

		for (int i = 0; i < noOfCourses; ++i)
		{
			infile >> coursePrefix >> courseNumber >> units >> grade;
			courseTemp.setCourseInfo(coursePrefix, courseNumber, units);
			courseList.addCourse(courseTemp);
			coursesCompleted.insert(make_pair(courseTemp, grade));
		}

		Student newStudent(id, firstName, lastName, isTuitionPaid, coursesCompleted);
		studentList.addStudent(newStudent);
		infile >> id;

		//*********************************************************
	}
}

void readData(const string& fileName,
	StudentList& studentList, CourseList& courseList,
	double& tuitionRate)
{
	ifstream infile;

	infile.open(fileName);

	if (!infile)
	{
		cerr << "Input file does not exist." << endl;
	}
	else
	{
		createLists(infile, studentList, courseList, tuitionRate);
	}

	infile.close();
}