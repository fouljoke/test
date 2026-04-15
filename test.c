#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<assert.h>

void main()
{
	int n = fork();
	fork();
	fork();
	if(n < 0)
	{
		printf("Fork Failed!");
		exit(1);
	}
	else if(n == 0)
	{
		printf("Child Process: %d\n", getpid());
	}
	else
	{
		printf("Parent Process: %d of %d\n", getpid(), n);
	}
}
