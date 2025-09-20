#pragma once






struct sqaureData {
    int smallestX;
    int biggestX;
    int smallestY;
    int biggestY;
    float r = 1.0f, g = 1.0f, b = 1.0f;
   

    sqaureData(int smallestX, int biggestX, int smallestY, int biggestY)
        : smallestX(smallestX), biggestX(biggestX), smallestY(smallestY), biggestY(biggestY){ }
};