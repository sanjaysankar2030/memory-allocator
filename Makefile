build :
	tcc main.c -o main.exe
run : build
	main.exe
