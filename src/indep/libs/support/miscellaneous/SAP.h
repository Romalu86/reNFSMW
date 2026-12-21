#pragma once
#include "../utility/UMath.h"

namespace SAP {
// Original template family; Node24 / Axis52 / Grid108 on PC Win32.
// T is a registered unconfirmed spelling of the original template parameter.
template<class T> class Grid
{
public:
    class Axis
    {
    public:
        class Node
        {
        public:
            Node(Axis& axis,Node*& root,float position)
                :mHead(0),mTail(0),mPosition(position),mSort(position),mAxis(axis),mRoot(root)
            {
                if(!mRoot) { mRoot=this; return; }
                Node* node=mRoot;
                Node* head=0;
                while(node && node->mPosition<position) {
                    head=node;
                    node=node->mTail;
                }
                if(head) Link(head,head->GetTail());
                else Link(mRoot->GetHead(),mRoot);
            }
            ~Node() { Unlink(); }
            Axis& GetAxis() { return mAxis; }
            Grid& GetGrid() { return mAxis.GetGrid(); }
            T& GetOwner() { return mAxis.GetOwner(); }
            bool IsValid() const;
            bool IsMin() { return this==&mAxis.GetMin(); }
            Node* GetTail() { return mTail; }
            Node* GetHead() { return mHead; }
            void SetPosition(float position) { mPosition=position; }
            float GetPosition() const { return mPosition; }
            void Unlink()
            {
                if(mRoot==this) mRoot=mTail;
                if(mHead) mHead->mTail=mTail;
                if(mTail) mTail->mHead=mHead;
                mTail=0;
                mHead=0;
            }
            void Link(Node* head,Node* tail)
            {
                Unlink();
                if(head) { mHead=head; head->mTail=this; }
                if(tail) {
                    mTail=tail;
                    tail->mHead=this;
                    if(mTail==mRoot) mRoot=this;
                }
            }
            static unsigned int Sweep(Node* root)
            {
                unsigned int count=0;
                for(Node* iter=root;iter;) {
                    Node* next=iter->mTail;
                    float position=iter->mPosition;
                    iter->mSort=position;
                    Node* node=iter->mHead;
                    Node* from=0;
                    while(node && position<node->mSort) {
                        from=node;node=node->mHead;++count;
                    }
                    if(from) iter->Link(from->mHead,from);
                    else {
                        node=iter->mTail;
                        from=0;
                        while(node && position>node->mSort) {
                            from=node;node=node->mTail;++count;
                        }
                        if(from) iter->Link(from,from->mTail);
                    }
                    ++count;
                    iter=next;
                }
                return count;
            }
        private:
            Node* mHead;
            Node* mTail;
            float mPosition;
            float mSort;
            Axis& mAxis;
            Node*& mRoot;
        };
        Axis(Grid& grid,Node*& root,float position,float radius)
            :mMin(*this,root,position-radius),mMax(*this,root,position+radius),mGrid(grid) {}
         // Proven implicit mMax/mMin cleanup; zero source credit.
        Node& GetMin() { return mMin; }
        // R26 full native inline address operation at6B5000 in the overlap walker.
        Node& GetMax() { return mMax; }
        Grid& GetGrid() { return mGrid; }
        T& GetOwner() { return mGrid.GetOwner(); }
        bool Overlaps() { return mMin.GetTail()!=&mMax; }
        void SetPosition(float position,float radius)
        {
            mMin.SetPosition(position-radius);
            mMax.SetPosition(position+radius);
        }
        bool IsValid() const;
    private:
        Node mMin;
        Node mMax;
        Grid& mGrid;
    };
    Grid(T& owner,const UMath::Vector3& position,float radius)
        :mX(*this,mRootX,position.x,radius),mZ(*this,mRootZ,position.z,radius),mOwner(owner) {}
     // Proven implicit mZ/mX cleanup; zero source credit.
    T& GetOwner() { return mOwner; }
    Axis& GetX() { return mX; }
    Axis& GetZ() { return mZ; }
    static typename Axis::Node* GetRootX() { return mRootX; }
    static typename Axis::Node* GetRootZ() { return mRootZ; }
    void SetPosition(const UMath::Vector3& position,float radius)
    {
        mX.SetPosition(position.x,radius);
        mZ.SetPosition(position.z,radius);
    }
    bool IsValid() const;
    bool Overlaps();
    static unsigned int SweepX() { return Axis::Node::Sweep(mRootX); }
    static unsigned int SweepZ() { return Axis::Node::Sweep(mRootZ); }
    static unsigned int Sweep()
    {
        unsigned int count=SweepZ();
        return count+SweepX();
    }
private:
    Axis mX;
    Axis mZ;
    T& mOwner;
    static typename Axis::Node* mRootX;
    static typename Axis::Node* mRootZ;
};

template<class T>
typename Grid<T>::Axis::Node* Grid<T>::mRootX = 0;
template<class T>
typename Grid<T>::Axis::Node* Grid<T>::mRootZ = 0;
}

namespace SAP {
// R25 provisional name for the two complete PC callback enumeration emissions.
// Original public accessors and original Node/Axis/Grid storage are retained.
template<class T>
void (*PcForEachOverlap(bool xprimary,void (*callback)(T&,T&,float),float cbparam))(T&,T&,float)
{
    typename Grid<T>::Axis::Node* iter=xprimary?Grid<T>::GetRootX():Grid<T>::GetRootZ();
    for(;iter;iter=iter->GetTail())
    {
        if(!iter->IsMin() || !iter->GetAxis().Overlaps()) continue;
        Grid<T>& grid=iter->GetGrid();
        typename Grid<T>::Axis& axis=xprimary?grid.GetZ():grid.GetX();
        const float fmin=axis.GetMin().GetPosition();
        const float fmax=axis.GetMax().GetPosition();
        typename Grid<T>::Axis::Node* end=&iter->GetAxis().GetMax();
        for(typename Grid<T>::Axis::Node* node=iter->GetTail();node!=end;node=node->GetTail())
        {
            if(!node->IsMin()) continue;
            Grid<T>& otherGrid=node->GetGrid();
            typename Grid<T>::Axis& otherAxis=xprimary?otherGrid.GetZ():otherGrid.GetX();
            const float otherMin=otherAxis.GetMin().GetPosition();
            const float otherMax=otherAxis.GetMax().GetPosition();
            if((otherMin>=fmin && otherMin<=fmax) ||
               (otherMax>=fmin && otherMax<=fmax) ||
               (otherMin<fmin && otherMax>fmax))
                callback(iter->GetOwner(),node->GetOwner(),cbparam);
        }
    }
    return callback;
}
}
