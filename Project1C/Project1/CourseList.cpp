/*
	Lerman, Josh (Team Leader)
	Craft, Mike // Member 2
	Nguyen, David // Member 3

	Fall 2026
	CS A250 - C++ 2

	Capstone Lab: Transcripts
*/

#include "CourseList.h"

#include <iostream>

using namespace std;

void CourseList::addCourse(const Course& course)
{
	courses.insert(course);
}

void CourseList::printCourses() const
{
	cout << "Courses in student records:" << endl << endl;
	for (const auto& course : courses)
	{
		cout << "     " << course.getCoursePrefix() << " "
			<< course.getCourseNumber() << endl;
	}
	cout << endl;
}
