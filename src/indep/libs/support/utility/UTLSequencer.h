#pragma once

namespace UTL {

template<class T>
class RepeatSequencer
{
public:
    RepeatSequencer(T& value) : mT(value) {}
    T& operator()() { return mT; }

private:
    T& mT;
};

}
