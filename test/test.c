#include <twui.h>

int main() {
	twin *root = twnew();
	twin *win1 = twnew();
	twin *win2 = twnew();	
	twsetparent(win1, root);
	twsetparent(win2, root);
	twresize(win1, 5, 10);
	twresize(win2, 5, 10);
	twprint(win1, 3, 0, "Hello World");
	twprint(win2, 1, 1, "TWUI Test");
	twfocus(win1);
	twrefresh(root);
	uint32_t ch = twgetch(win1);
	twexit();
	return 0;
}
