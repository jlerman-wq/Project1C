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

void CourseList::addCourse(const Course& course)
{
	courses.insert(course);
}
void CourseList::printCourses() const
{
	std::cout << "Courses in student records:" << std::endl << std::endl;
	for (const auto& course : courses)
	{
		std::cout << "     " << course.getCoursePrefix() << " " << course.getCourseNumber() << std::endl;
	}
	std::cout << std::endl;
}