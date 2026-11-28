#include <hls_stream.h>
#include <ap_axi_sdata.h>

using namespace std;

typedef ap_axis<32,2,5,6> int_side_ch;

void ack(hls:: stream<int_side_ch> &inStream , hls:: stream<int_side_ch> &outStream,int gain);


int main() 
{ 

	hls:: stream<int_side_ch> inputStream;
	hls:: stream<int_side_ch> outputStream;

			int_side_ch val_in1;
			val_in1.data=3;
			val_in1.keep=1;
			val_in1.strb=1;
			val_in1.last=0;
			val_in1.user=1;
			val_in1.id=0;
			val_in1.dest=0;
			inputStream<<val_in1;


			int_side_ch val_in2;
			val_in2.data=9;
			val_in2.keep=1;
			val_in2.strb=1;
			val_in2.last=1;
			val_in2.user=1;
			val_in2.id=0;
			val_in2.dest=0;
			inputStream<<val_in2;

	ack(inputStream, outputStream, 1);




			int_side_ch val_out;

			outputStream.read(val_out);
			cout<<" ACK("<<val_in1.data<<","<<val_in2.data<<") = "<< val_out.data<<endl;


    return 0; 
} 
