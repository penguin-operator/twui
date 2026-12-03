# agents.md
[readme.md](readme.md)

## codingstyle
- no spaces for indentation, only tabs
- no comments
- no empty lines within function and type bodies
- no prefixes for enum constants

## workflow
- focus the first the deepest nested uncomplete task from [the list](todo.md),
	when *fully* done, mark it as complete
- implement the function if its body is empty, by the [list](include/twui.h), then
	make its example in the [test file](test/test.c)
- the [test file](test/test.c) must represent a fully-featured application, so we
	build the core lib first, then test its functions and features on real-like app
- never touch the [makefile](makefile) and other buildsystems files
