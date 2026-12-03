/*
	Lerman, Josh (Team Leader)
	Craft, Mike // Member 2
	Nguyen, David // Member 3

	Fall 2026
	CS A250 - C++ 2

	Capstone Lab: Transcripts
*/

#include "StudentList.h"
#include <iostream>
#include <iomanip>

using namespace std;

void StudentList::addStudent(const Student& student)
{
	Node* newNode = new Node(student, nullptr);

	if (first == nullptr)
		first = newNode;
	else
		last->setNext(newNode);

	last = newNode;
	++count;
}

int StudentList::getNoOfStudents() const
{
	return count;
}

void StudentList::printStudentByID(int id, double tuitionRate) const
{
	Node* current = first;

	while (current != nullptr && current->getStudent().getID() != id)
	{
		current = current->getNext();
	}

	if (current != nullptr)
		current->getStudent().printStudentInfo(tuitionRate);
	else
		cout << "No students with ID " << id
			<< " found in the list." << endl;
}

void StudentList::printStudentByName(const string& lastName) const
{
	Node* current = first;
	bool found = false;

	while (current != nullptr)
	{
		if (current->getStudent().getLastName() == lastName)
		{
			current->getStudent().printStudent();
			found = true;
		}
		current = current->getNext();
	}

	if (!found)
	{
		cout << "No students with last name " << lastName
			<< " is on the list." << endl;
	}
}

void StudentList::printStudentsByCourse(const string& coursePrefix,
	int courseNumber) const
{
	Node* current = first;
	bool found = false;

	while (current != nullptr)
	{
		if (current->getStudent().isCourseCompleted(
			coursePrefix, courseNumber))
		{
			current->getStudent().printStudent();
			found = true;
		}
		current = current->getNext();
	}

	if (!found)
	{
		cout << "No students enrolled in " << coursePrefix << " "
			<< courseNumber << "." << endl;
	}
}

void StudentList::printAllStudents(double tuitionRate) const
{
	Node* current = first;

	while (current != nullptr)
	{
		current->getStudent().printStudentInfo(tuitionRate);
		current = current->getNext();
		cout << endl;
	}
}

void StudentList::printStudentsToFile(ofstream& outputFile,
	double tuitionRate) const
{
	const string separator = "-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*"
		"-*-*-*-*-*-*-*-*-*-*-*-*-*-";
	Node* current = first;

	while (current != nullptr)
	{
		const Student& student = current->getStudent();
		const auto courses = student.getCoursesCompleted();

		outputFile << "Student Name: "
			<< student.getLastName() << ", "
			<< student.getFirstName() << '\n';
		outputFile << "Student ID: " << student.getID() << '\n';
		outputFile << "Number of courses enrolled: "
			<< student.getNumberOfCourses() << "\n\n";
		outputFile << "CourseNo  Units  Grade\n";

		for (auto courseIterator = courses.begin();
			 courseIterator != courses.end(); ++courseIterator)
		{
			outputFile << courseIterator->first
				.getCoursePrefix()
				<< ' '
				<< courseIterator->first.getCourseNumber()
				<< setw(5)
				<< courseIterator->first.getCourseUnits()
				<< setw(7);
			if (student.isTuitionPaid())
				outputFile << courseIterator->second;
			else
				outputFile << setw(8) << "***";
			outputFile << '\n';
		}

		outputFile << "Total number of credit hours: "
			<< student.getUnitsCompleted() << '\n';
		if (student.isTuitionPaid())
		{
			outputFile << fixed << setprecision(2)
				<< "Current Term GPA: "
				<< student.calculateGPA() << '\n';
		}
		else
		{
			outputFile << "*** Grades are being held for "
				"not paying "
				"the tuition. ***\n";
			outputFile << fixed << setprecision(2)
				<< "Amount Due: $"
				<< student.billingAmount(tuitionRate)
				<< '\n';
		}
		outputFile << '\n' << separator << '\n';
		current = current->getNext();
	}
}

void StudentList::printStudentsOnHold(double tuitionRate) const
{
	Node* current = first;
	bool found = false;

	cout << fixed << showpoint << setprecision(2);

	while (current != nullptr)
	{
		if (!current->getStudent().isTuitionPaid())
		{
			current->getStudent().printStudent();
			cout << "      Amount Due: $"
				<< current->getStudent().billingAmount(
					tuitionRate) << endl;
			found = true;
		}
		current = current->getNext();
	}

	if (!found)
	{
		cout << "There are no students on hold." << endl;
	}
}

void StudentList::clearStudentList()
{
	if (first != nullptr)
	{
		while (first != nullptr)
		{
			Node* current = first;
			first = first->getNext();
			delete current;
		}
	}

	last = nullptr;
	count = 0;
}

StudentList::~StudentList()
{
	if (first != nullptr)
		clearStudentList();
}
