// ASCII ART GENERATOR
#include<iostream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
using namespace std;
int main(void)
{
	int height, width, channels;
	
//	char my_ascii[] = "@#BW8gMN6&9RQqE0d$DbpmOa5AH2GZeKPS3X4U%kwohFVyzIsCu{xfn}tJTi17c=jYL?l[]v<>+|)r(/\\*_!;^~\":,-'. ";
	char my_ascii[] = "@%#*+=-:. ";
	
	int size = sizeof(my_ascii) / sizeof(my_ascii[0]) - 1;
	
	constexpr int KEEP_ORIGINAL_CHANNELS = 0;
	
	unsigned char *data = stbi_load("snapshot.jpg", &width, &height, &channels, KEEP_ORIGINAL_CHANNELS);
	
	if(data == nullptr)
	{
		cout<<stbi_failure_reason();
		return 1;
	}
	else
	{
		cout<<"Image loaded successfully"<<endl;
		cout<<"Height: "<<height<<endl
		    <<"Width: "<<width<<endl
		    <<"Channels: "<<channels<<endl;
	}
	
	int desired_width = 80;
	int new_height = (height * desired_width * 0.5) / width;
	int x_step = width / desired_width;
	int y_step = height / new_height;
	
	for(int y = 0; y < height; y+=y_step)
	{
		for(int x = 0; x < width; x+=x_step)
		{
			double gray_sum = 0;
			int pixel_count = 0;
			
			// processing pixels inside the block
			for(int by = y; by < y + y_step && by < height; by++)
			{
				for(int bx = x; bx < x + x_step && bx < width; bx++)
				{
					int index = (by * width + bx) * channels;
					
					int r = data[index];
					int g = data[index + 1];
					int b = data[index + 2];
					
					float gray = (0.299 * r) + (0.587 * g) + (0.114 * b);
					
					gray = ((gray - 60) * 255.0) / (160 - 60);
					
					if(gray < 0)
					{
						gray = 0;
					}
					if(gray > 255)
					{
						gray = 255;
					}
					
					gray_sum += gray;
					pixel_count++;
				}
			}
			double avg_gray = gray_sum / pixel_count;
			
			int i = (avg_gray / 255.0) * (size - 1);
			
			cout<<my_ascii[i];
		}
		cout<<endl;
	}
	
	stbi_image_free(data);
}