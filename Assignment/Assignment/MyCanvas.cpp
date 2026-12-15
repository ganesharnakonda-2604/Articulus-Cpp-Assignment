
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <limits>

MyCanvas::MyCanvas()
    : _isDragging(false)
    , _hasCircle(false)
    , _centerX(0.0f)
    , _centerY(0.0f)
    , _radius(0.0f)
    , _innerRadius(0.0f)
    , _outerRadius(0.0f)
{
}

MyCanvas::~MyCanvas()
{
}

// Create 400 evenly spaced grid points.
void MyCanvas::initializeGrid()
{
    _gridPoints.clear();

    if (_width == 0 || _height == 0)
        return;

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            GridPoint point;

            point.x = (col + 1) * (_width / 21.0f);
            point.y = (row + 1) * (_height / 21.0f);
            point.selected = false;

            _gridPoints.push_back(point);
        }
    }
}

// Reset the previous circle and grid selections.
void MyCanvas::resetCircle()
{
    _hasCircle = false;
    _radius = 0.0f;
    _innerRadius = 0.0f;
    _outerRadius = 0.0f;

    for (size_t i = 0; i < _gridPoints.size(); ++i)
        _gridPoints[i].selected = false;
}

// Draw all 400 grid points.
void MyCanvas::drawGrid()
{
    for (size_t i = 0; i < _gridPoints.size(); ++i)
    {
        if (_gridPoints[i].selected)
        {
            drawPoint(
                static_cast<GLint>(_gridPoints[i].x),
                static_cast<GLint>(_gridPoints[i].y),
                0, 0, 255);
        }
        else
        {
            drawPoint(
                static_cast<GLint>(_gridPoints[i].x),
                static_cast<GLint>(_gridPoints[i].y),
                127, 127, 127);
        }
    }
}

// Select the grid points nearest to the circle circumference.
void MyCanvas::rasterizeCircle()
{
    const int sectors = 72;

    std::vector<int> bestPoint(sectors, -1);
    std::vector<float> bestError(
        sectors, std::numeric_limits<float>::max());

    const float pi = 3.14159265358979323846f;
    const float twoPi = 2.0f * pi;

    float spacing = _width / 21.0f;
    float tolerance = spacing * 0.8f;

    float minDistance = std::numeric_limits<float>::max();
    float maxDistance = 0.0f;

    // Find the closest grid point in each angular sector.
    for (size_t i = 0; i < _gridPoints.size(); ++i)
    {
        float dx = _gridPoints[i].x - _centerX;
        float dy = _gridPoints[i].y - _centerY;

        float distance = std::sqrt(dx * dx + dy * dy);
        float error = std::fabs(distance - _radius);

        float angle = std::atan2(dy, dx);

        if (angle < 0.0f)
            angle += twoPi;

        int sector = static_cast<int>(
            angle * sectors / twoPi);

        if (sector >= sectors)
            sector = sectors - 1;

        if (error < bestError[sector])
        {
            bestError[sector] = error;
            bestPoint[sector] = static_cast<int>(i);
        }
    }

    // Select representative points within the tolerance.
    for (int sector = 0; sector < sectors; ++sector)
    {
        int index = bestPoint[sector];

        if (index >= 0 && bestError[sector] <= tolerance)
        {
            _gridPoints[index].selected = true;

            float dx = _gridPoints[index].x - _centerX;
            float dy = _gridPoints[index].y - _centerY;

            float distance = std::sqrt(dx * dx + dy * dy);

            if (distance < minDistance)
                minDistance = distance;

            if (distance > maxDistance)
                maxDistance = distance;
        }
    }

    if (minDistance != std::numeric_limits<float>::max())
    {
        _innerRadius = minDistance;
        _outerRadius = maxDistance;
    }
    else
    {
        _innerRadius = 0.0f;
        _outerRadius = 0.0f;
    }
}

// Draw the complete application.
void MyCanvas::display()
{
    clear();

    if (_gridPoints.empty())
        initializeGrid();

    drawGrid();

    if (_hasCircle || _isDragging)
    {
        glLineWidth(3.0f);

        drawCircle(
            static_cast<GLint>(_centerX),
            static_cast<GLint>(_centerY),
            static_cast<GLuint>(_radius + 0.5f),
            0, 0, 255);

        glLineWidth(1.0f);

        if (_hasCircle && _innerRadius > 0.0f)
        {
            drawCircle(
                static_cast<GLint>(_centerX),
                static_cast<GLint>(_centerY),
                static_cast<GLuint>(_innerRadius + 0.5f),
                255, 0, 0);

            drawCircle(
                static_cast<GLint>(_centerX),
                static_cast<GLint>(_centerY),
                static_cast<GLuint>(_outerRadius + 0.5f),
                255, 0, 0);
        }
    }

    swapBuffers();
}

// Handle mouse button presses and releases.
void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            if (_gridPoints.empty())
                initializeGrid();

            resetCircle();

            _centerX = static_cast<float>(x);
            _centerY = static_cast<float>(y);

            _radius = 0.0f;
            _isDragging = true;
        }
        else if (state == GLUT_UP && _isDragging)
        {
            float dx = x - _centerX;
            float dy = y - _centerY;

            _radius = std::sqrt(dx * dx + dy * dy);

            _isDragging = false;
            _hasCircle = true;

            rasterizeCircle();
        }
    }

    refresh();
}

// Update the temporary circle while dragging.
void MyCanvas::onMouseMotion(int x, int y)
{
    if (_isDragging)
    {
        float dx = x - _centerX;
        float dy = y - _centerY;

        _radius = std::sqrt(dx * dx + dy * dy);

        refresh();
    }
}

// Keyboard handling.
void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    if (key == 27)
    {
        exit(0);
    }

    refresh();
}
