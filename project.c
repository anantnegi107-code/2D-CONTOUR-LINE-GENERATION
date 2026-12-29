#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* ============================================================
   SETTINGS
   ============================================================ */

#define ROWS 100
#define COLS 100

#define WIDTH  600
#define HEIGHT 600

#define PI 3.14159265358979323846


/* ============================================================
   POINT STRUCTURE
   ============================================================ */

typedef struct
{
    double x;
    double y;
} Point;


/* ============================================================
   GLOBAL 2D SCALAR FIELD
   ============================================================ */

double field[ROWS][COLS];


/* ============================================================
   FUNCTION 1
   GENERATE THE 2D SCALAR FIELD

       z = sin(x) * cos(y)

   x : 0 to 4*pi
   y : 0 to 4*pi
   ============================================================ */

void generateField(void)
{
    int i, j;

    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            double x;
            double y;

            x = 4.0 * PI * j / (COLS - 1);
            y = 4.0 * PI * i / (ROWS - 1);

            field[i][j] = sin(x) * cos(y);
        }
    }
}


/* ============================================================
   FUNCTION 2
   CREATE WHITE RGB IMAGE
   ============================================================ */

unsigned char *createImage(int width, int height)
{
    unsigned char *image;
    int i;

    image = (unsigned char *)
            malloc(width * height * 3);

    if (image == NULL)
    {
        return NULL;
    }

    /* White background */

    for (i = 0; i < width * height * 3; i++)
    {
        image[i] = 255;
    }

    return image;
}


/* ============================================================
   FUNCTION 3
   CHECK WHETHER A CONTOUR LEVEL IS CROSSED
   ============================================================ */

int crossedLevel(double v1,
                 double v2,
                 double level)
{
    if ((v1 < level && v2 >= level) ||
        (v2 < level && v1 >= level))
    {
        return 1;
    }

    return 0;
}


/* ============================================================
   FUNCTION 4
   LINEAR INTERPOLATION

                 level - v1
       t = ----------------------
                   v2 - v1

       P = P1 + t(P2 - P1)
   ============================================================ */

Point interpolatePoint(Point p1,
                       Point p2,
                       double v1,
                       double v2,
                       double level)
{
    Point result;
    double t;

    if (fabs(v2 - v1) < 1e-12)
    {
        t = 0.5;
    }
    else
    {
        t = (level - v1) / (v2 - v1);
    }

    result.x =
        p1.x + t * (p2.x - p1.x);

    result.y =
        p1.y + t * (p2.y - p1.y);

    return result;
}


/* ============================================================
   FUNCTION 5
   SIMPLE RAY TRACING / RAY MARCHING THROUGH ONE ROW

   Ray:

       R(t) = O + tD

   For horizontal ray:

       O = (0,row)
       D = (1,0)

   This function finds all level crossings along one ray.
   ============================================================ */

void traceRay(int row, double level)
{
    int x;

    for (x = 0; x < COLS - 1; x++)
    {
        double v1 = field[row][x];
        double v2 = field[row][x + 1];

        if (crossedLevel(v1, v2, level))
        {
            double t;
            double xHit;
            double yHit;

            if (fabs(v2 - v1) < 1e-12)
            {
                t = 0.5;
            }
            else
            {
                t = (level - v1)
                    / (v2 - v1);
            }

            xHit = x + t;
            yHit = row;

            /*
               Remove this comment if you want
               every ray intersection printed.

            printf(
                "Ray %d: Hit = (%lf, %lf)\n",
                row,
                xHit,
                yHit
            );
            */

            /*
               xHit and yHit are the ray/contour
               intersection coordinates.
            */

            (void)xHit;
            (void)yHit;
        }
    }
}


/* ============================================================
   FUNCTION 6
   SEND HORIZONTAL RAYS THROUGH THE ENTIRE FIELD
   ============================================================ */

void rayMarching(double level)
{
    int y;

    for (y = 0; y < ROWS; y++)
    {
        traceRay(y, level);
    }
}


/* ============================================================
   FUNCTION 7
   CONVERT GRID COORDINATES TO IMAGE COORDINATES
   ============================================================ */

Point gridToImage(Point p)
{
    Point result;

    result.x =
        p.x * (WIDTH - 1)
        / (COLS - 1);

    result.y =
        p.y * (HEIGHT - 1)
        / (ROWS - 1);

    return result;
}


/* ============================================================
   FUNCTION 8
   SET A PIXEL BLACK
   ============================================================ */

void setPixel(unsigned char *image,
              int x,
              int y)
{
    int index;

    if (x < 0 || x >= WIDTH ||
        y < 0 || y >= HEIGHT)
    {
        return;
    }

    index =
        (y * WIDTH + x) * 3;

    image[index]     = 0;   /* Red   */
    image[index + 1] = 0;   /* Green */
    image[index + 2] = 0;   /* Blue  */
}


/* ============================================================
   FUNCTION 9
   DRAW LINE USING BRESENHAM'S ALGORITHM
   ============================================================ */

void drawLine(unsigned char *image,
              Point p1,
              Point p2)
{
    Point a;
    Point b;

    int x1, y1;
    int x2, y2;

    int dx, dy;
    int sx, sy;

    int err;
    int e2;

    a = gridToImage(p1);
    b = gridToImage(p2);

    x1 = (int)round(a.x);
    y1 = (int)round(a.y);

    x2 = (int)round(b.x);
    y2 = (int)round(b.y);

    dx = abs(x2 - x1);
    dy = abs(y2 - y1);

    if (x1 < x2)
        sx = 1;
    else
        sx = -1;

    if (y1 < y2)
        sy = 1;
    else
        sy = -1;

    err = dx - dy;

    while (1)
    {
        setPixel(image, x1, y1);

        if (x1 == x2 &&
            y1 == y2)
        {
            break;
        }

        e2 = 2 * err;

        if (e2 > -dy)
        {
            err = err - dy;
            x1 = x1 + sx;
        }

        if (e2 < dx)
        {
            err = err + dx;
            y1 = y1 + sy;
        }
    }
}


/* ============================================================
   FUNCTION 10
   MARCHING SQUARES

   Each cell:

       P1 -------- P2
        |           |
        |   CELL    |
        |           |
       P4 -------- P3

   Weights:

        1 -------- 2
        |          |
        |          |
        8 -------- 4
   ============================================================ */

void marchingSquares(double level,
                     unsigned char *image)
{
    int i;
    int j;

    for (i = 0; i < ROWS - 1; i++)
    {
        for (j = 0; j < COLS - 1; j++)
        {
            double v1;
            double v2;
            double v3;
            double v4;

            Point P1;
            Point P2;
            Point P3;
            Point P4;

            Point top;
            Point right;
            Point bottom;
            Point left;

            int caseNumber;


            /* --------------------------------
               GET FOUR CORNER VALUES
               -------------------------------- */

            v1 = field[i][j];

            v2 =
                field[i][j + 1];

            v3 =
                field[i + 1][j + 1];

            v4 =
                field[i + 1][j];


            /* --------------------------------
               GRID COORDINATES
               -------------------------------- */

            P1.x = j;
            P1.y = i;

            P2.x = j + 1;
            P2.y = i;

            P3.x = j + 1;
            P3.y = i + 1;

            P4.x = j;
            P4.y = i + 1;


            /* --------------------------------
               DETERMINE CASE NUMBER
               -------------------------------- */

            caseNumber = 0;

            if (v1 >= level)
            {
                caseNumber += 1;
            }

            if (v2 >= level)
            {
                caseNumber += 2;
            }

            if (v3 >= level)
            {
                caseNumber += 4;
            }

            if (v4 >= level)
            {
                caseNumber += 8;
            }


            /* --------------------------------
               FIND INTERSECTIONS
               -------------------------------- */

            if (crossedLevel(
                    v1,
                    v2,
                    level))
            {
                top =
                    interpolatePoint(
                        P1,
                        P2,
                        v1,
                        v2,
                        level
                    );
            }


            if (crossedLevel(
                    v2,
                    v3,
                    level))
            {
                right =
                    interpolatePoint(
                        P2,
                        P3,
                        v2,
                        v3,
                        level
                    );
            }


            if (crossedLevel(
                    v4,
                    v3,
                    level))
            {
                bottom =
                    interpolatePoint(
                        P4,
                        P3,
                        v4,
                        v3,
                        level
                    );
            }


            if (crossedLevel(
                    v1,
                    v4,
                    level))
            {
                left =
                    interpolatePoint(
                        P1,
                        P4,
                        v1,
                        v4,
                        level
                    );
            }


            /* ====================================
               HANDLE THE 16 CASES
               ==================================== */

            switch (caseNumber)
            {
                /* ----------------------------
                   CASE 0 and CASE 15

                   No contour
                   ---------------------------- */

                case 0:
                case 15:

                    break;


                /* ----------------------------
                   CASE 1 and CASE 14

                   TOP <-> LEFT
                   ---------------------------- */

                case 1:
                case 14:

                    drawLine(
                        image,
                        top,
                        left
                    );

                    break;


                /* ----------------------------
                   CASE 2 and CASE 13

                   TOP <-> RIGHT
                   ---------------------------- */

                case 2:
                case 13:

                    drawLine(
                        image,
                        top,
                        right
                    );

                    break;


                /* ----------------------------
                   CASE 3 and CASE 12

                   LEFT <-> RIGHT
                   ---------------------------- */

                case 3:
                case 12:

                    drawLine(
                        image,
                        left,
                        right
                    );

                    break;


                /* ----------------------------
                   CASE 4 and CASE 11

                   RIGHT <-> BOTTOM
                   ---------------------------- */

                case 4:
                case 11:

                    drawLine(
                        image,
                        right,
                        bottom
                    );

                    break;


                /* ----------------------------
                   CASE 5

                   Ambiguous
                   ---------------------------- */

                case 5:
                {
                    double center;

                    center =
                        (v1 + v2 + v3 + v4)
                        / 4.0;

                    if (center >= level)
                    {
                        drawLine(
                            image,
                            top,
                            right
                        );

                        drawLine(
                            image,
                            left,
                            bottom
                        );
                    }
                    else
                    {
                        drawLine(
                            image,
                            top,
                            left
                        );

                        drawLine(
                            image,
                            right,
                            bottom
                        );
                    }

                    break;
                }


                /* ----------------------------
                   CASE 6 and CASE 9

                   TOP <-> BOTTOM
                   ---------------------------- */

                case 6:
                case 9:

                    drawLine(
                        image,
                        top,
                        bottom
                    );

                    break;


                /* ----------------------------
                   CASE 7 and CASE 8

                   LEFT <-> BOTTOM
                   ---------------------------- */

                case 7:
                case 8:

                    drawLine(
                        image,
                        left,
                        bottom
                    );

                    break;


                /* ----------------------------
                   CASE 10

                   Ambiguous
                   ---------------------------- */

                case 10:
                {
                    double center;

                    center =
                        (v1 + v2 + v3 + v4)
                        / 4.0;

                    if (center >= level)
                    {
                        drawLine(
                            image,
                            top,
                            left
                        );

                        drawLine(
                            image,
                            right,
                            bottom
                        );
                    }
                    else
                    {
                        drawLine(
                            image,
                            top,
                            right
                        );

                        drawLine(
                            image,
                            left,
                            bottom
                        );
                    }

                    break;
                }
            }
        }
    }
}


/* ============================================================
   FUNCTION 11
   WRITE IMAGE TO 24-BIT BMP FILE
   ============================================================ */

void writeBMP(const char *filename,
              unsigned char *image,
              int width,
              int height)
{
    FILE *file;

    unsigned char fileHeader[14] = {0};
    unsigned char infoHeader[40] = {0};

    int rowSize;
    int padding;
    int imageSize;
    int fileSize;

    int x;
    int y;
    int p;


    /* --------------------------------
       CALCULATE BMP SIZE
       -------------------------------- */

    rowSize = width * 3;

    padding =
        (4 - (rowSize % 4)) % 4;

    imageSize =
        (rowSize + padding)
        * height;

    fileSize =
        54 + imageSize;


    /* --------------------------------
       BMP FILE HEADER
       -------------------------------- */

    fileHeader[0] = 'B';
    fileHeader[1] = 'M';

    fileHeader[2] =
        (unsigned char)(fileSize);

    fileHeader[3] =
        (unsigned char)(fileSize >> 8);

    fileHeader[4] =
        (unsigned char)(fileSize >> 16);

    fileHeader[5] =
        (unsigned char)(fileSize >> 24);

    /*
       Pixel data starts after
       14 + 40 = 54 bytes
    */

    fileHeader[10] = 54;


    /* --------------------------------
       BMP INFORMATION HEADER
       -------------------------------- */

    infoHeader[0] = 40;


    /* Width */

    infoHeader[4] =
        (unsigned char)(width);

    infoHeader[5] =
        (unsigned char)(width >> 8);

    infoHeader[6] =
        (unsigned char)(width >> 16);

    infoHeader[7] =
        (unsigned char)(width >> 24);


    /* Height */

    infoHeader[8] =
        (unsigned char)(height);

    infoHeader[9] =
        (unsigned char)(height >> 8);

    infoHeader[10] =
        (unsigned char)(height >> 16);

    infoHeader[11] =
        (unsigned char)(height >> 24);


    /*
       Number of colour planes
    */

    infoHeader[12] = 1;


    /*
       24 bits per pixel
    */

    infoHeader[14] = 24;


    /* --------------------------------
       OPEN FILE
       -------------------------------- */

    file = fopen(
        filename,
        "wb"
    );

    if (file == NULL)
    {
        printf(
            "Error: could not create BMP file.\n"
        );

        return;
    }


    /* --------------------------------
       WRITE HEADERS
       -------------------------------- */

    fwrite(
        fileHeader,
        1,
        14,
        file
    );

    fwrite(
        infoHeader,
        1,
        40,
        file
    );


    /* --------------------------------
       WRITE PIXEL DATA

       BMP stores rows bottom-to-top.
       -------------------------------- */

    for (y = height - 1;
         y >= 0;
         y--)
    {
        for (x = 0;
             x < width;
             x++)
        {
            int index;

            unsigned char r;
            unsigned char g;
            unsigned char b;

            index =
                (y * width + x) * 3;

            r = image[index];
            g = image[index + 1];
            b = image[index + 2];


            /*
               BMP uses BGR order
            */

            fputc(b, file);
            fputc(g, file);
            fputc(r, file);
        }


        /* Row padding */

        for (p = 0;
             p < padding;
             p++)
        {
            fputc(0, file);
        }
    }


    fclose(file);
}


/* ============================================================
   MAIN FUNCTION
   ============================================================ */

int main(void)
{
    unsigned char *image;

    double levels[] =
    {
        -0.8,
        -0.6,
        -0.4,
        -0.2,
         0.0,
         0.2,
         0.4,
         0.6,
         0.8
    };

    int numberOfLevels;

    int i;


    printf(
        "Generating scalar field...\n"
    );


    /* ========================================================
       STEP 1
       Generate z = sin(x)cos(y)
       ======================================================== */

    generateField();


    /* ========================================================
       STEP 2
       Create output image
       ======================================================== */

    image =
        createImage(
            WIDTH,
            HEIGHT
        );

    if (image == NULL)
    {
        printf(
            "Memory allocation failed.\n"
        );

        return 1;
    }


    numberOfLevels =
        sizeof(levels)
        / sizeof(levels[0]);


    /* ========================================================
       STEP 3
       RAY MARCHING

       Finds level crossings along horizontal rays.
       ======================================================== */

    printf(
        "Performing ray marching...\n"
    );

    for (i = 0;
         i < numberOfLevels;
         i++)
    {
        rayMarching(
            levels[i]
        );
    }


    /* ========================================================
       STEP 4
       MARCHING SQUARES

       Reconstructs and draws complete contour lines.
       ======================================================== */

    printf(
        "Performing Marching Squares...\n"
    );

    for (i = 0;
         i < numberOfLevels;
         i++)
    {
        marchingSquares(
            levels[i],
            image
        );
    }


    /* ========================================================
       STEP 5
       SAVE IMAGE
       ======================================================== */

    printf(
        "Writing BMP image...\n"
    );

    writeBMP(
        "contours.bmp",
        image,
        WIDTH,
        HEIGHT
    );


    /* ========================================================
       STEP 6
       CLEAN UP
       ======================================================== */

    free(image);


    printf("\nDone!\n");

    printf(
        "Output file: contours.bmp\n"
    );


    return 0;
}