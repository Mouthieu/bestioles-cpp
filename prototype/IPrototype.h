#ifndef _Prototype_H_
#define _Prototype_H_

class IPrototype
{
    public : 
    virtual IPrototype* clone() const = 0;
    virtual ~IPrototype() = default;
};

#endif