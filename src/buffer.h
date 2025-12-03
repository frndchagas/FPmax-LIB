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

#ifndef BUFFERCLASS
#define BUFFERCLASS
#define L2BITS	        0x3
#define MULTOF		8

class memory{
private:
	int BUFPOS;
	long BUFS_BIG;
	long BUFS_SMALL;
	int BUFSBSWITCH;
	char **buffer;
	int bufcount;
	char **start;
	unsigned int *rest;
	unsigned int *restsize;
	char *markbuf;
	int markcount;
	unsigned int markrest;
private:
	int switchbuf(unsigned int i);
	void init();
public:
	memory();
	memory(int bufpos, long bufs_small, long bufs_big, int bufsbswitch);
	~memory();
	void freebuf(unsigned int MR, int MC, char* MB);
	char * newbuf(unsigned int num,unsigned int size);
	char* bufmark(unsigned int*, int*);
	void buffree();
	bool half(){return BUFPOS/(BUFPOS-bufcount) > 2;}
};
#endif
