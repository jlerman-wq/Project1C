/*
    Lerman, Josh (Team Leader)
	Craft, Mike // Member 2
	Nguyen, David // Member 3

	Fall 2026
	CS A250 - C++ 2

	Capstone Lab: Transcripts
*/

#include "OutputHandler.h"

#include "Course.h"
#include "Student.h"

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

void printAllStudentsToFile(
    const StudentList& studentList, double tuitionRate)
{
    // Declare stream object
    ofstream outfile;

    // Ask user for the output filename
    string nameOfFile;
    cout << " => Enter a name for the output file "
        << "(include the .txt extension):\n";
    cin >> nameOfFile;

    outfile.open(nameOfFile);

    if (outfile.fail())
    {
        cerr << "\n => Output file opening failed.\n";
    }
    else
    {
	    //*********************************************************
		// Write your implementation here.
		//*********************************************************
        outfile << "-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-\n"
            << "            UNOFFICIAL TRANSCRIPTS\n"
            << "-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-\n\n";
        studentList.printStudentsToFile(outfile, tuitionRate);
        	
		
        //*********************************************************
        outfile.close();

        if (outfile)
        {
            cout << "\n => File \"" << nameOfFile
                << "\" was created successfully.\n";
        }
        else
        {
            cerr << "\n => Error writing to the file.\n";
        }
    }
}