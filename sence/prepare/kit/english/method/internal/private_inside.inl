bool Prepare::private_inside(float x, float y, float left, float bottom, float right, float top) const {
    return x >= left && x <= right && y >= bottom && y <= top;
}
