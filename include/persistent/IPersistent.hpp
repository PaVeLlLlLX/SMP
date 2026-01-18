#pragma once

namespace persistent {
    template <typename T>
    class IPersistent {
    public:
        virtual ~IPersistent() = default;
    };
    
}