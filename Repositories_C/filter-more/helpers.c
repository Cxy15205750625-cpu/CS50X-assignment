#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width]){
  int average = round(
    (image[height][width].rgbtBlue +
     image[height][width].rgbtGreen +
     image[height][width].rgbtRed) / 3.0
    )
  image[height][width].rgbtBlue = average;
  image[height][width].rgbtGreen = average;
  image[height][width].rgbtRed = average;
  
  return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width]){
  for(int i = 0; i < height; ++i){
    for(int j = 0; j < width / 2; ++j){
      int x = width - 1 -j;
      RGBTRIPLE temp = image[i][j];
      image[i][j] = image[i][x];
      image[i][x] = temp;
    }
  }
    return;
}

// Blur image
// 对于每个像素点，计算周围相邻一周的像素点的平均值，然后将他替换掉，
void blur(int height, int width, RGBTRIPLE image[height][width]){
  RGBTRIPLE copy[height][width];

  for(int i = 0; i < height; ++i){
    for(int j = 0; j < width; ++j){
      copy[i][j] = image[i][j];
    }
  }
  
  for (int i = 0; i < height; ++i){
    for (int j = 0; j < width; ++j){
      int sumBlue = 0;
      int sumGreen = 0;
      int sumRed = 0;
      int count = 0;

      for (int k = i - 1; k < i + 2; ++k){
        for (int h = j - 1; h < j + 2; ++h){
          if (k >= 0 && k < height &&
              h >= 0 && h < width){
              sumBlue += copy[k][h].rgbtBlue;
	      sumGreen += copy[k][h].rgbtGreen;
	      sumRed += copy[k][h].rgbtRed;
	      count++;
              }
         }
      }

      int averageBlue = round((double) sumBlue / count);
      int averageGreen = round((double) sumGreen / count);
      int averageRed = round((double) sumRed / count);
      
      image[i][j].rgbtBlue = averageBlue;
      image[i][j].rgbtGreen = averageGreen;
      image[i][j].rgbtRed = averageRed;
    }
  }
  return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    return;
}
