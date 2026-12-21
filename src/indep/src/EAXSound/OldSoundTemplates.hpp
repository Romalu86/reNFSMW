#pragma once
// Original template names and own scopes; float PC implementations are the behavior evidence.


template <typename T>
inline T smooth(T curr, T target, T delta)
{
    if (target > curr + delta) return curr + delta;
    if (target < curr - delta) return curr - delta;
    return target;
}


template <typename T>
inline T smooth(T curr, T target, T deltaUp, T deltaDown)
{
    if (target > curr + deltaUp) return curr + deltaUp;
    if (target < curr - deltaDown) return curr - deltaDown;
    return target;
}
