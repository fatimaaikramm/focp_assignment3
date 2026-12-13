#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
// Image size and filter size
const int SIZE = 5;
const int FILTER_SIZE = 3;
// Function to generate random image
void generateImage(int image[][SIZE])
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            image[i][j] = rand() % 256;
        }
    }
    cout << "Random image generated successfully" << endl;
}
// Function to display an image
void displayImage(int image[][SIZE])
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            cout << image[i][j] << "\t";
        }
        cout << endl;
    }
}
// Function to select a filter
void selectFilter(int kernel[][FILTER_SIZE],
    int& divisor, bool& filterSelected,
    bool& convolutionApplied)
{
    int choice;
    cout << "Select a Filter: " << endl;
    cout << "1. Averaging Filter" << endl;
    cout << "2. Sharpening Filter" << endl;
    cout << "3. Edge Detection Filter" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    // Reset the previous selection
    filterSelected = false;
    convolutionApplied = false;
    if (choice == 1)
    {
        // Averaging filter
        int temp[FILTER_SIZE][FILTER_SIZE] =
        {
            {1, 1, 1},
            {1, 1, 1},
            {1, 1, 1}
        };

        for (int i = 0; i < FILTER_SIZE; i++)
        {
            for (int j = 0; j < FILTER_SIZE; j++)
            {
                kernel[i][j] = temp[i][j];
            }
        }
        divisor = 9;
        filterSelected = true;
        cout << "Averaging Filter Selected." << endl;
    }
    else if (choice == 2)
    {
        // Sharpening filter
        int temp[FILTER_SIZE][FILTER_SIZE] =
        {
            {0, -1, 0},
            {-1, 5, -1},
            {0, -1, 0}
        };

        for (int i = 0; i < FILTER_SIZE; i++)
        {
            for (int j = 0; j < FILTER_SIZE; j++)
            {
                kernel[i][j] = temp[i][j];
            }
        }
        divisor = 1;
        filterSelected = true;
        cout << "Sharpening Filter Selected." << endl;
    }
    else if (choice == 3)
    {
        // Edge detection filter
        int temp[FILTER_SIZE][FILTER_SIZE] =
        {
            {0, -1, 0},
            {-1, 4, -1},
            {0, -1, 0}
        };

        for (int i = 0; i < FILTER_SIZE; i++)
        {
            for (int j = 0; j < FILTER_SIZE; j++)
            {
                kernel[i][j] = temp[i][j];
            }
        }
        divisor = 1;
        filterSelected = true;
        cout << "Edge Detection Filter Selected." << endl;
    }
    else
    {
        cout << "Invalid filter choice" << endl;
    }
}
// Function to apply convolution
void applyConvolution(int image[][SIZE],
    int result[][SIZE],
    int kernel[][FILTER_SIZE],
    int divisor)
{
    int reversedKernel[FILTER_SIZE][FILTER_SIZE];
// Reverse the filter kernel
    for (int i = 0; i < FILTER_SIZE; i++)
    {
        for (int j = 0; j < FILTER_SIZE; j++)
        {
            reversedKernel[i][j] =
                kernel[FILTER_SIZE - 1 - i]
                [FILTER_SIZE - 1 - j];
        }
    }
    // Apply convolution using nested loops
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            int sum = 0;

            for (int m = 0; m < FILTER_SIZE; m++)
            {
                for (int n = 0; n < FILTER_SIZE; n++)
                {
                    int row = i + m - 1;
                    int col = j + n - 1;

                    // Check image boundaries
                    if (row >= 0 && row < SIZE &&
                        col >= 0 && col < SIZE)
                    {
                        sum = sum +
                            image[row][col] *
                            reversedKernel[m][n];
                    }
                }
            }
            // Divide for averaging filter
            int value = sum / divisor;
            // Restrict pixel values between 0 and 255
            if (value < 0)
            {
                value = 0;
            }
            else if (value > 255)
            {
                value = 255;
            }
            result[i][j] = value;
        }
    }
    cout << "\nConvolution applied successfully!\n";
}
// Main function
int main()
{
    int image[SIZE][SIZE];
    int result[SIZE][SIZE];
    int kernel[FILTER_SIZE][FILTER_SIZE];
    int divisor = 1;
    bool imageGenerated = false;
    bool filterSelected = false;
    bool convolutionApplied = false;
    int choice;
    // Initialize random number generator
    srand(time(0));
    do
    {
        cout << "========== IMAGE PROCESSING ==========\n";
        cout << "1. Generate Random Image" << endl;
        cout << "2. Display Original Image" << endl;
        cout << "3. Select Filter" << endl;
        cout << "4. Apply Convolution" << endl;
        cout << "5. Show Resulting Image" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: " << endl;
        cin >> choice;
        switch (choice)
        {
        case 1:
            generateImage(image);
            imageGenerated = true;
            convolutionApplied = false;
            break;
        case 2:
            if (imageGenerated)
            {
                cout << "Original Image: " << endl;
                displayImage(image);
            }
            else
            {
                cout << "Error: Generate an image first" << endl;
            }
            break;
        case 3:
            selectFilter(kernel, divisor,
                filterSelected,
                convolutionApplied);
            break;
        case 4:
            if (!imageGenerated)
            {
                cout << "Error: Generate an image first!" << endl;
            }
            else if (!filterSelected)
            {
                cout << "Error: Select a filter first" << endl;
            }
            else
            {
                applyConvolution(image, result,
                    kernel, divisor);

                convolutionApplied = true;
            }
            break;
        case 5:
            if (convolutionApplied)
            {
                cout << "Resulting Image:" << endl;
                displayImage(result);
            }
            else
            {
                cout << "Error: Apply convolution first" << endl;
            }
            break;
        case 0:
            cout << "Program ended. Thank you!" << endl;
            break;
        default:
            cout << "Invalid menu choice! Try again." << endl;
        }
    } while (choice != 0);

    return 0;
}