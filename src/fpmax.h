#include "fp_tree.h"

class FPmax
{
	public:

		FPmax(char const * in, char const * out, int minsup);
		FPmax(Dataset* dataset, int minsup, unsigned int nlargest);
		~FPmax();

		FISet* run();

		int *ITlen;
		int* bran;
		int* prefix;

		int* order_item;
		int* item_order;
		bool* current_fi = NULL;
		int* compact;
		int* supp = NULL;

		MFI_tree** mfitrees;
		CFI_tree** cfitrees;

		::stack* list;
		int TRANSACTION_NO=0;
		int ITEM_NO=100;
		int THRESHOLD;

		memory* fp_buf;

		void printLen();

	private:

		Data* fdat;
		FSout* fout;
		int minsup;
		unsigned int nlargest;
};

void fpmax(char const * in, char const * out, unsigned int minsup);
void fpmax(char const * in, char const * out, unsigned int minsup, unsigned int nlargest);
FISet* fpmax(Dataset* dataset, unsigned int minsup, unsigned int nlargest=0);
