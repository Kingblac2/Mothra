#pragma once
#include<memory>

namespace mth
{

    namespace internal_ptr_deleter
    {
        /*
         * The custom deleter template is needed to ensure that an 'internal_ptr'
         * based object will self destroy upon going out of scope.
         */
        template <class T>
        void deleter(T* victim)
        {
            delete victim;
        }
    } // namespace internal_ptr_deleter

    // Pointer to unique implementation
    template<class T,class Deleter = void(*)(T*)>
    using internal_ptr = std::unique_ptr<T, Deleter>;


    /*
     * This factory method will take any required arguments and forward them into a
     * new instance of the 'internal_ptr' type and wires in the custom deleter on the way.
    */
    template<class T, class... Args>
    inline internal_ptr<T> make_internal_ptr(Args&&... args)
    {
        return internal_ptr<T>(new T(std::forward<Args>(args)...), &internal_ptr_deleter::deleter<T>);
    }

}