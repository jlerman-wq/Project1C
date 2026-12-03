/*
    Lerman, Josh (Team Leader)
	Craft, Mike // Member 2
	Nguyen, David // Member 3

	Fall 2026
	CS A250 - C++ 2

	Capstone Lab: Transcripts
*/

#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include "CourseList.h"
#include "StudentList.h"

#include <iostream>
#include <fstream>

const double TUITION_RATE = 350.0;

void createLists(std::ifstream& infile,
    StudentList& studentList, CourseList& courseList,
    double& tuitionRate);

void readData(const std::string& fileName,
	StudentList& studentList, CourseList& courseList,
	double& tuitionRate);

#endif
