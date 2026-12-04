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

void StudentList::printStudentsToFile(ofstream& outfile,
	double tuitionRate) const
{
	const string separator =
		"-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-";
	Node* current = first;
	bool firstStudent = true;

	while (current != nullptr)
	{
		const Student& student = current->getStudent();
		const auto courses = student.getCoursesCompleted();

		if (!firstStudent)
			outfile << separator << "\n\n";
		outfile << "Student Name: " << student.getLastName() << ", "
			<< student.getFirstName() << '\n';
		outfile << "Student ID: " << student.getID() << '\n';
		outfile << "Number of courses enrolled: "
			<< student.getNumberOfCourses()
			<< "\n\n";
		outfile << "CourseNo  Units  Grade\n";

		for (auto iter = courses.begin(); iter != courses.end(); ++iter)
		{
			outfile << iter->first.getCoursePrefix() << ' '
				<< iter->first.getCourseNumber()
				<< setw(5) << iter->first.getCourseUnits() << setw(7);
			if (student.isTuitionPaid())
				outfile << iter->second;
			else
				outfile << setw(8) << "***";
			outfile << '\n';
		}

		outfile << "Total number of credit hours: "
			<< student.getUnitsCompleted() << '\n';
		if (student.isTuitionPaid())
		{
			outfile << fixed << setprecision(2)
				<< "Current Term GPA: " << student.calculateGPA() << '\n';
		}
		else
		{
			outfile << "*** Grades are being held for not paying "
				<< "the tuition. ***\n";
			outfile << fixed << setprecision(2)
				<< "Amount Due: $"
				<< student.billingAmount(tuitionRate) << '\n';
		}
		outfile << '\n';
		current = current->getNext();
		firstStudent = false;
	}
	if (!firstStudent)
		outfile << separator << '\n';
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
			cout << "    Amount Due: $"
				<< current->getStudent().billingAmount(tuitionRate) << endl;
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