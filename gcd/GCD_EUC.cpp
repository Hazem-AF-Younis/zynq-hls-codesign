// C++ program to demonstrate 
// Basic Euclidean Algorithm 
//#include <bits/stdc++.h>
#include <hls_stream.h>
#include <ap_axi_sdata.h>
#include <math.h>
#include <ap_int.h>
#include <iostream>

using namespace std;

typedef ap_axis <16,2,5,6> int_side_ch;
  

unsigned int my_array[9]={22,0,0,0,0,0,0,0,0}; //array holding values of A
unsigned int you_array[9]={10,13,40,33,0,15,3,52,66}; //array holding values of B
unsigned int gcd_array[9]={0,0,0,0,0,0,0,0,0}; //Array displaying GCD values

void gcd(hls:: stream<int_side_ch> &inStream , hls:: stream<int_side_ch> &outStream,int gain)//,int a, int b,int &t)
{ 
#pragma HLS INTERFACE axis port=inStream
#pragma HLS INTERFACE axis port=outStream
#pragma HLS INTERFACE s_axilite port=return bundle=CRTL_BUS
#pragma HLS INTERFACE s_axilite port=gain bundle=CRTL_BUS
		int_side_ch val_in;
		int_side_ch val_out;
		int ex=0,ze=0;
		int step=0; // recursive step counter



		for(int i = 0; i < 18; i++)
			{

			val_in= inStream.read();
			if (i<9)
				{
					my_array[ex]=(int)val_in.data+gain; 	//populate A with stream values
					ex++;
				}

			else if (i>=9)						//in case you want to  populate b from stream but i defined it
			{
				you_array[ze]=(int)val_in.data ;
				ze++;
			}
			}

			int gcd=0;
			int my,you;	//used as place holders for recursive steps

			cout<<" my array"<<endl;			//print A array
			    for(int i = 0; i < 9; i++)
			    {

			          cout<< my_array[i]<<" ";

			    }

			    cout<<endl<<"you array"<<endl;		//print B array

			    for(int i = 0; i < 9; i++)
			    {

			    	cout<< you_array[i]<<" ";

			    }
			    cout<<endl;



			for(int j = 0; j < 9; j++) 	//euclids algorithm
			{

				my=my_array[j];
				you=you_array[j];

				if (my_array[j]==0)		//if A=0
				{
					gcd=you_array[j];
					step++;
				}

				else if (you_array[j]==0)		//if B=0
				{
					gcd=my_array[j];
					step++;
				}

				else if (my_array[j]>you_array[j] && my_array[j] % you_array[j] != 0)	//when A>B & A%B!=0
				{
					step++;
					while(my % you != 0)
					{
						gcd=my % you;
						my=you;
						you=gcd;
						step++;
					}
				}

				else if(my_array[j]>you_array[j] && my_array[j] % you_array[j] == 0)	//when A>B & A%B=0
				{
					gcd=you_array[j];
					step++;
				}

				else if (you_array[j]>my_array[j]  && you_array[j] % my_array[j] != 0)	//when B>A & B%A!=0
				{
					step++;
					while(you % my != 0)
					{
						gcd=you % my;
						you=my;
						my=gcd;
						step++;
					}
				}
				else if(you_array[j]>my_array[j] && you_array[j] % my_array[j] == 0)	//when B>A & B%A=0
				{
						gcd=my_array[j];
						step++;
				}

								cout<<" a is "<<my_array[j]<<endl<<" b is "
									<<you_array[j]<<endl<<" gcd is "<<gcd<<endl<<"rec steps= "
									<<step<<endl<<endl;  		//print results
								step=0;							//reset recursive step counter
								gcd_array[j]=gcd;				// populate gcd array for output


			}


			for(int i = 0; i < 9; i++)		//populate output stream
			  {
					  val_out.keep= val_in.keep;
					  val_out.strb= val_in.strb;
					  val_out.user= val_in.user;
					  val_out.dest= val_in.dest;
					  val_out.id= val_in.id;

					  if (i==8)  //&& j==2)
					  {
						  val_out.last=val_in.last;
					  }
					  else
					  {
						  val_out.last=0;
					  }



					  val_out.data= gcd_array[i];
					  outStream.write(val_out);
			  }

}


