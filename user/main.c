#include <at32f435_437.h>
#include <system_at32f435.h>

uint64_t i = 0,j = 0;
int main()
{
	while(1)
	{
		if(i++ == 8000000)
		{
			 i = 0;
			 j += 1;
		}
	}
}

