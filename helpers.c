#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{   
    (void)image;
    //loop over all pixels
    for( int i = 0; i < height ; i++)
    {
        for( int j = 0; j <width; j++)
        {
            //take average of red, green, and blue
            int average = round (image[i][j].rgbtRed + image [i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0;

            //update pixel values
            image[i][j].rgbtRed = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtBlue = average;

        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    (void)image;
     //loop over all pixels
     for( int i = 0; i < height ; i++)
     {
         for( int j = 0; j <width; j++)
         {
            //compute sepia values
            int sepiaRed =round (.393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen + .189 * image[i][j].rgbtBlue);
            //makes sure the result is 255
            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }

            int sepiaGreen = round(.349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen + .168 * image[i][j].rgbtBlue);

            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }
            int sepiaBlue =  round(.272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen + .131 * image[i][j].rgbtBlue);

            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }
            
            // update pixel values
            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;

         }
        }
        return;
}      

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    (void)image;
    //loop over all pixels
    for( int i = 0; i < height ; i++)
    {
        for( int j = 0; j < width / 2; j++)
        {
            //swap pixels
            RGBTRIPLE temp = image[i][j];
            image[i][j]= image[i][width -j -1];
            image[i][width -j -1] = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    (void)image;
      
    
        // Create a temporary copy of the image to store the original values
        RGBTRIPLE temp[height][width];
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
            {
                temp[i][j] = image[i][j];
            }
        }
    
        // Loop over each pixel in the image
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
            {
                int redSum = 0, greenSum = 0, blueSum = 0;
                int count = 0;
    
                // Loop over the 3x3 grid around the pixel
                for (int di = -1; di <= 1; di++)
                {
                    for (int dj = -1; dj <= 1; dj++)
                    {
                        int ni = i + di; // Neighbor row
                        int nj = j + dj; // Neighbor column
    
                        // Check if the neighbor is within bounds
                        if (ni >= 0 && ni < height && nj >= 0 && nj < width)
                        {
                            redSum += temp[ni][nj].rgbtRed;
                            greenSum += temp[ni][nj].rgbtGreen;
                            blueSum += temp[ni][nj].rgbtBlue;
                            count++;
                        }
                    }
                }
    
                // Calculate the average color values
                image[i][j].rgbtRed = round((float)redSum / count);
                image[i][j].rgbtGreen = round((float)greenSum / count);
                image[i][j].rgbtBlue = round((float)blueSum / count);
            }
        }
    
    return;
}
