/*
   Author:  Jianfei Zhu
            Concordia University
   Date:    Sep. 26, 2003

Copyright (c) 2003, Concordia University, Montreal, Canada
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

   - Redistributions of source code must retain the above copyright notice,
       this list of conditions and the following disclaimer.
   - Redistributions in binary form must reproduce the above copyright
       notice, this list of conditions and the following disclaimer in the
       documentation and/or other materials provided with the distribution.
   - Neither the name of Concordia University nor the names of its
       contributors may be used to endorse or promote products derived from
       this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
THE POSSIBILITY OF SUCH DAMAGE.

*/

#ifndef _FP_TREE_CLASS
#define _FP_TREE_CLASS

#include <fstream>
#include "buffer.h"
#include "data.h"
#include "fp_node.h"
#include "fsout.h"

#define SORTHRESH 9

class FP_tree {
public:
	int itemno;
	int *order;
	int *table;

public:
	~FP_tree(){};
};

class FI_tree : public FP_tree{
public:
	Fnode* Root;
	Fnode** head;

	int** array;
	int* count;
	double level_25;
	MFI_tree* LMaxsets;
	CFI_tree* LClose;

private:
	void insert(int* compact, int counts, int current);
	void scan1_DB(FI_tree*);
	void scan2_DB(FI_tree*, Fnode*);
	int conditional_pattern_base(int, bool=false)const;
	int conditional_pattern_base(Fnode*, bool=false)const;
	memory* allocate_buf(int sequence, int iteration, int ms);
	void fill_count(int*, int);
	void cal_level_25();
	void powerset(int*, int, int*, int, int, FSout*)const;

public:
	void init(int Itemno, int new_item_no);
	void set_max_tree(MFI_tree* lmfisets){LMaxsets = lmfisets;};
	void set_close_tree(CFI_tree* lclose){LClose = lclose;};
	~FI_tree(){};
	void free();

	void scan1_DB(Data*);
	void scan2_DB(Data*);
	bool Single_path(bool=false)const;
	void generate_all(int, FSout*)const;

	int FP_growth(FSout* fout);
	int FPmax(FSout*);
	int FPclose(FSout*);
};

class MFI_tree : public FP_tree{
public:
	Mnode* Root;
	Mnode **head;

	int MFSNo;
	int posi;
	memory* Max_buf;
public:
	void init(memory*, FI_tree*, MFI_tree*, Mnode*, int);
	~MFI_tree();

	bool is_subset();
	void insert(bool* origin, int);
	void insert(int*, int, int);
};

class CFI_tree : public FP_tree {
public:
	Cnode* Root;
	Cnode **head;

	memory* Close_buf;
	int CloseNo;
	int posi;
public:
	void init(memory*, FI_tree*, CFI_tree*, Cnode*, int);
	~CFI_tree();

	bool is_subset(int Count)const;
	void insert(bool*, int, int);
	void insert(int*, int, int, int);
	bool generate_close(int, int, FSout*);
	void order_FS(int*, int, int);
};

class stack{
public:
	int top;
	int* FS;
	int* counts;
public:
	stack(int, bool=false);
	~stack();

	void insert(FI_tree* fptree);
};

#endif
