/*
	Lerman, Josh (Team Leader)
	Craft, Mike // Member 2
	Nguyen, David // Member 3

	Fall 2026
	CS A250 - C++ 2

	Capstone Lab: Transcripts
*/

#ifndef COURSELIST_H
#define COURSELIST_H

#include "Course.h"

#include <set>

class CourseList
{
public:
	void addCourse(const Course& course);

	void printCourses() const;

private:
	std::set<Course> courses;
};

#endif
