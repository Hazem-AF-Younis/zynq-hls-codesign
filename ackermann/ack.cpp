	// C++ program to demonstrate
// Ackerman's function
#include <hls_stream.h>
#include <ap_axi_sdata.h>
#include <math.h>
#include <ap_int.h>
#include <iostream>
#include <stdio.h>
//#include <stack>

using namespace std;

typedef ap_axis <32,2,5,6> int_side_ch;

#define SIZE 20000

unsigned int stack[SIZE];

int top = -1;


void push(int value)
{
	if (top < SIZE - 1)
	{
		if (top < 0)
		{
			stack[0] = value;
			top = 0;
		}
		else
		{
			stack[top + 1] = value;
			top++;
		}
	}
	else
	{
		printf("Stackoverflow!!!!\n");
	}
}

int pop()
{

		int n = stack[top];
		top--;
		return n;

}

int Top()
{
	return stack[top];
}

int isempty()
{
	return top < 0;
}

//void display()
//{
//	int i;
//	for (i = 0; i <= top; i++)
//	{
//		printf("%d\n", stack[i]);
//	}
//}
void ack(hls:: stream<int_side_ch> &inStream , hls:: stream<int_side_ch> &outStream,int gain)
{ 
#pragma HLS INTERFACE axis port=inStream
#pragma HLS INTERFACE axis port=outStream
#pragma HLS INTERFACE s_axilite port=return bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=gain bundle=CRTL_BUS
		int_side_ch ax,bx;
		int_side_ch val_out;
		int x=0,y=0,f=0;


		ax=inStream.read();
		bx=inStream.read();


				x=(int)ax.data;
				y=(int)bx.data ;


				push(x);
				while(!isempty())
					{

						x= Top();
						pop();

					if (x == 0)// || y == 0)
							y += x + 1;
						else if (y == 0)
						{

							push(x - 1);
							y=1;
						}
						else
						{
							push(x - 1);
							push(x);
							y--;
						}

					}
							val_out.data= y;
							 outStream.write(val_out);
							return;

}






