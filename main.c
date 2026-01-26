#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

# define RESX 1200
# define RESY 1200

long double maxitr = 1000;

struct boundry
{
  long double x1, y1, x2, y2;
};

struct color
{
  int r, g, b;
};

uint8_t* create_mandel(struct boundry b);
long double map_range(long double v, long double old_min, long double old_max, long double new_min, long double new_max);
void save_image(uint8_t* img, char* file_name);
struct boundry zoom(long double rc, double ic, struct boundry b, double z);
struct color* color_grad(struct color c1, struct color c2, int steps);

int main()
{
  struct boundry b = {-1.5, -1.5, 1.5, 1.5};
  char file_name[50];
  for(int i = 0; i < 60*30; i++)
  {
    b = zoom( -0.5251993,-0.5251993 ,b, 1.01);
    uint8_t* img = create_mandel(b);
    printf("%d\n", i);
    sprintf(file_name, "results/%04d.ppm", i);
    save_image(img, file_name);
    free(img);
  }
  return 0;
}

uint8_t* create_mandel(struct boundry b)
{
  uint8_t* img = (uint8_t*)malloc(3*RESX*RESY * sizeof(uint8_t));
  struct color c1 = {155, 0, 0};
  struct color c2 = {205, 255, 100};
  int palettesize = 1024;
  struct color* palette = color_grad(c1, c2, palettesize);
  long double minval = 1000;
  long double maxval = -1000;
  for(int i = 0; i < RESX*RESY; i++)
  {
    int pix = i * 3;
    long double x = map_range(i % RESX, 0, RESX, b.x1, b.x2);
    long double y = map_range(i / RESY, 0, RESY, b.y1, b.y2);
    int n = 0;
    long double a = x;
    long double b = y;
    while(n < maxitr)
    {
      long double aa = a*a - b*b;
      long double bb = 2 * a * b;
      a = aa + x;
      b = bb + y;
      // a = aa + (-0.4);
      // b = bb + 0.6;
      if (a*a + b*b > 4)
        break;
      n++;
    }
    long double br = map_range(n, 0, maxitr, 0, 1);
    int brsq = map_range(sqrt(br), 0, 1, 0, palettesize);
    if(n >= (int)maxitr)
    {
      img[pix] = 0;
      img[pix+1] = 0;
      img[pix+2] = 0;
    }
    else
    {
      img[pix] = palette[brsq].r;
      img[pix+1] = palette[brsq].g;
      img[pix+2] = palette[brsq].b;
    }
  }
  free(palette);
  return img;
}

long double map_range(long double v, long double old_min, long double old_max, long double new_min, long double new_max)
{
  return ((v - old_min) / (old_max - old_min)) * (new_max - new_min) + new_min;
}

void save_image(uint8_t* img, char* file_name)
{
  char metadata[] = "P6\n1200 1200\n255\n";
  FILE *fp;
  fp = fopen(file_name, "wb");
  size_t n = sizeof(metadata) / sizeof(metadata[0]);
  fwrite(metadata, sizeof(char), n-1, fp);
  fwrite(img, sizeof(uint8_t), 3*RESX*RESY, fp);
  fclose(fp);
}

struct boundry zoom(long double rc, double ic, struct boundry b, double z)
{
  long double width = (b.x2  - b.x1) / z;
  long double height = (b.y2 - b.y1) / z;
  return (struct boundry) {
    rc - width / 2,
    ic - height / 2,
    rc + width / 2,
    ic + height / 2
  };
}

struct color* color_grad(struct color c1, struct color c2, int steps)
{
  struct color* colors = (struct color*)malloc(steps * sizeof(struct color));
  for(int i = 0; i < steps; i++)
  {
    colors[i].r = c1.r + ((c2.r-c1.r) * ((1.0/steps) * (i+1.0)));
    colors[i].g = c1.g + ((c2.g-c1.g) * ((1.0/steps) * (i+1.0)));
    colors[i].b = c1.b + ((c2.b-c1.b) * ((1.0/steps) * (i+1.0)));
  }
  return colors;
}

struct color* color_grad3(struct color c1, struct color c2, struct color c3, int steps)
{
  struct color* colors = (struct color*)malloc(steps * sizeof(struct color));
  for(int i = 0; i < steps/2; i++)
  {
    colors[i].r = c1.r + ((c2.r-c1.r) * ((1.0/steps) * (i+1.0)));
    colors[i].g = c1.g + ((c2.g-c1.g) * ((1.0/steps) * (i+1.0)));
    colors[i].b = c1.b + ((c2.b-c1.b) * ((1.0/steps) * (i+1.0)));
  }
  return colors;
}
