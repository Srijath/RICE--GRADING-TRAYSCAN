// grade.hpp - turning measured blobs into a grading result.
#pragma once

#include <map>
#include <string>
#include <vector>

#include "trayscan/measure.hpp"

namespace trayscan {

struct Variety {
    std::string code;
    std::string name;
    double avg_whole_length_mm = 0;
    double whole_area_mm2 = 0;
};

// Reads data/varieties.csv. Keyed by variety code, for example "MSR-SL".
std::map<std::string, Variety> load_varieties(const std::string& path);

enum class GrainClass { Dust, Edge, Foreign, Discoloured, Cluster, Whole, Broken };

// "dust", "edge", "foreign", "discoloured", "cluster", "whole", "broken"
const char* class_name(GrainClass c);

// Rule G5. px_per_mm comes from the photo header (scale_px_per_mm).
GrainClass classify(const Blob& b, const Variety& v, double px_per_mm);

// Rule G6. How many grains a cluster probably contains (at least 2).
int cluster_estimate(const Blob& b, const Variety& v, double px_per_mm);

struct Summary {
    int whole = 0;
    int broken = 0;
    double broken_pct = 0;
    int discoloured = 0;
    int foreign = 0;
    int clusters = 0;
    int cluster_grains = 0;
    int dust = 0;
    int edge = 0;
};

// Rule G7. Counts every blob once.
Summary summarise(const std::vector<Blob>& blobs, const Variety& v, double px_per_mm);

// Rule G8. The one-line summary, without a trailing newline.
std::string summary_line(const std::string& sample, const std::string& variety_code, const Summary& s);

}  // namespace trayscan
