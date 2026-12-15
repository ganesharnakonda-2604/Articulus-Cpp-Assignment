
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

class MyCanvas : public Canvas
{
private:
    struct GridPoint
    {
        float x;
        float y;
        bool selected;
    };

    static const int GRID_SIZE = 20;

    std::vector<GridPoint> _gridPoints;

    bool _isDragging;
    bool _hasCircle;

    float _centerX;
    float _centerY;
    float _radius;

    float _innerRadius;
    float _outerRadius;

    void initializeGrid();
    void rasterizeCircle();
    void resetCircle();
    void drawGrid();

public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
};

#endif // MyCanvas_h
