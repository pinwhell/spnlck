#include <spnlck/spnlck.h>

int main()
{
	spnlck l; spnlck_init(&l);
	spnlck_acquire(&l);

	spnlck_release(&l);
}