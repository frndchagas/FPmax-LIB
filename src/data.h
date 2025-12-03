#ifndef _DATA_CLASS
#define _DATA_CLASS

#include <stdio.h>
#include <stdlib.h>
#include <list>
#include <set>

#define TransLen 50

typedef std::list<std::set<int>> Dataset;

class Transaction
{
public:

	Transaction():maxlength(TransLen), length(0){ t = new int[maxlength];}
	void DoubleTrans(int);
	~Transaction(){delete []t;}

	int maxlength;
	int length;
	int *t;
};

class Data
{
 public:

	Data(char const *filename);
	Data(Dataset* dataset);
	~Data();
	int isOpen();
	void close(){if(in)fclose(in);}

	Transaction *getNextTransaction();

 private:

	FILE *in;
	Dataset* dataset;
	Dataset::iterator nextTransaction;
};

#endif
