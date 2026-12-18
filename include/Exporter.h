#pragma once
#include "Image.h"
#include <ostream>
class IPNMExporter {
public:
    virtual ~IPNMExporter() = default;
    virtual void write(const Image &image, std::ostream &out) const = 0;
};

class P3Exporter : public IPNMExporter {
public:
    void write(const Image &image, std::ostream &out) const override;
};

class P2Exporter : public IPNMExporter {
public:
    void write(const Image &image, std::ostream &out) const override;
};