
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <limits>

MyCanvas::MyCanvas()
    : _hasCircle(false),
    _centerX(0.0f),
    _centerY(0.0f),
    _radius(0.0f)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::initializeGrid()
{
    _gridPoints.clear();

    if (_width <= 0 || _height <= 0)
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

void MyCanvas::clearSelection()
{
    for (size_t i = 0; i < _gridPoints.size(); ++i)
        _gridPoints[i].selected = false;

    _hasCircle = false;
    _centerX = 0.0f;
    _centerY = 0.0f;
    _radius = 0.0f;
}

void MyCanvas::display()
{
    clear();

    if (_gridPoints.empty())
        initializeGrid();

    drawGrid();

    if (_hasCircle)
    {
        drawCircle(
            static_cast<GLint>(_centerX),
            static_cast<GLint>(_centerY),
            static_cast<GLuint>(_radius + 0.5f),
            0, 0, 255);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        if (_gridPoints.empty())
            initializeGrid();

        int nearestIndex = -1;
        float nearestDistance = std::numeric_limits<float>::max();

        for (size_t i = 0; i < _gridPoints.size(); ++i)
        {
            float dx = _gridPoints[i].x - x;
            float dy = _gridPoints[i].y - y;

            float distance = std::sqrt(dx * dx + dy * dy);

            if (distance < nearestDistance)
            {
                nearestDistance = distance;
                nearestIndex = static_cast<int>(i);
            }
        }

        float spacing = _width / 21.0f;
        float threshold = spacing * 0.45f;

        if (nearestIndex >= 0 && nearestDistance <= threshold)
        {
            _gridPoints[nearestIndex].selected =
                !_gridPoints[nearestIndex].selected;

            _hasCircle = false;
        }
    }

    refresh();
}


bool MyCanvas::fitCircle()
{
    double meanX = 0.0;
    double meanY = 0.0;
    int count = 0;

    // Calculate the average position of selected points.
    for (size_t i = 0; i < _gridPoints.size(); ++i)
    {
        if (!_gridPoints[i].selected)
            continue;

        meanX += _gridPoints[i].x;
        meanY += _gridPoints[i].y;
        ++count;
    }

    if (count < 3)
    {
        std::cout << "Select at least three points." << std::endl;
        return false;
    }

    meanX /= count;
    meanY /= count;

    // Find the largest distance from the average position.
    double scale = 0.0;

    for (size_t i = 0; i < _gridPoints.size(); ++i)
    {
        if (!_gridPoints[i].selected)
            continue;

        double dx = _gridPoints[i].x - meanX;
        double dy = _gridPoints[i].y - meanY;
        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance > scale)
            scale = distance;
    }

    if (scale <= 1e-12)
    {
        std::cout << "Cannot fit a circle: points are degenerate."
            << std::endl;
        return false;
    }

    // Build normalized least-squares sums.
    double su = 0.0, sv = 0.0;
    double suu = 0.0, svv = 0.0, suv = 0.0;
    double suz = 0.0, svz = 0.0, sz = 0.0;

    for (size_t i = 0; i < _gridPoints.size(); ++i)
    {
        if (!_gridPoints[i].selected)
            continue;

        double u = (_gridPoints[i].x - meanX) / scale;
        double v = (_gridPoints[i].y - meanY) / scale;
        double z = u * u + v * v;

        su += u;
        sv += v;
        suu += u * u;
        svv += v * v;
        suv += u * v;
        suz += u * z;
        svz += v * z;
        sz += z;
    }

    // Normal equations for:
    // u*u + v*v + A*u + B*v + C = 0
    double matrix[3][4] =
    {
        { suu, suv, su, -suz },
        { suv, svv, sv, -svz },
        { su,  sv,  static_cast<double>(count), -sz }
    };

    // Find the largest matrix coefficient for a relative pivot test.
    double matrixScale = 0.0;

    for (int row = 0; row < 3; ++row)
    {
        for (int col = 0; col < 3; ++col)
        {
            if (std::fabs(matrix[row][col]) > matrixScale)
                matrixScale = std::fabs(matrix[row][col]);
        }
    }

    if (matrixScale <= 1e-12)
    {
        std::cout << "Cannot fit a circle: points are degenerate."
            << std::endl;
        return false;
    }

    // Gaussian elimination with partial pivoting.
    for (int col = 0; col < 3; ++col)
    {
        int pivotRow = col;

        for (int row = col + 1; row < 3; ++row)
        {
            if (std::fabs(matrix[row][col]) >
                std::fabs(matrix[pivotRow][col]))
            {
                pivotRow = row;
            }
        }

        if (std::fabs(matrix[pivotRow][col]) <
            matrixScale * 1e-8)
        {
            std::cout << "Cannot fit a circle: points are degenerate "
                << "or nearly collinear." << std::endl;
            return false;
        }

        for (int j = col; j < 4; ++j)
        {
            double temp = matrix[col][j];
            matrix[col][j] = matrix[pivotRow][j];
            matrix[pivotRow][j] = temp;
        }

        for (int row = col + 1; row < 3; ++row)
        {
            double factor = matrix[row][col] / matrix[col][col];

            for (int j = col; j < 4; ++j)
                matrix[row][j] -= factor * matrix[col][j];
        }
    }

    // Back substitution.
    double solution[3] = { 0.0, 0.0, 0.0 };

    for (int row = 2; row >= 0; --row)
    {
        double value = matrix[row][3];

        for (int j = row + 1; j < 3; ++j)
            value -= matrix[row][j] * solution[j];

        solution[row] = value / matrix[row][row];
    }

    double A = solution[0];
    double B = solution[1];
    double C = solution[2];

    double normalizedCenterX = -A / 2.0;
    double normalizedCenterY = -B / 2.0;

    double radiusSquared =
        (A * A + B * B) / 4.0 - C;

    if (!std::isfinite(normalizedCenterX) ||
        !std::isfinite(normalizedCenterY) ||
        !std::isfinite(radiusSquared) ||
        radiusSquared <= 0.0)
    {
        std::cout << "Invalid circle fit." << std::endl;
        return false;
    }

    double normalizedRadius = std::sqrt(radiusSquared);

    // Convert the result back to canvas coordinates.
    double centerX = meanX + scale * normalizedCenterX;
    double centerY = meanY + scale * normalizedCenterY;
    double radius = scale * normalizedRadius;

    if (!std::isfinite(centerX) ||
        !std::isfinite(centerY) ||
        !std::isfinite(radius))
    {
        std::cout << "Invalid circle result." << std::endl;
        return false;
    }

    _centerX = static_cast<float>(centerX);
    _centerY = static_cast<float>(centerY);
    _radius = static_cast<float>(radius);

    std::cout << "Best-fit circle calculated." << std::endl;
    std::cout << "Center: (" << _centerX
        << ", " << _centerY << ")" << std::endl;
    std::cout << "Radius: " << _radius << std::endl;

    return true;
}


void MyCanvas::onKeyboard(
    unsigned char key, int x, int y)
{
    if (key == 27)
    {
        exit(0);
    }
    else if (key == 'g' || key == 'G')
    {
        _hasCircle = fitCircle();
    }
    else if (key == 'c' || key == 'C')
    {
        clearSelection();
        std::cout << "Grid cleared." << std::endl;
    }

    refresh();
}
