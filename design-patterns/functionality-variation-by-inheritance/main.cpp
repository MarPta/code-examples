#include <iostream>
#include <vector>
#include <string>
#include <algorithm>  // std::max

using Length = std::uint32_t;
using Zone = std::string;
using Metric = std::uint32_t;

struct VoyagePlan {
    Length length;
    Zone zone;
};
struct DoneVoyage {
    VoyagePlan plan;
    Metric profit;
};
using CaptainHistory = std::vector<DoneVoyage>;

// Forward declarations
std::string Rating(const VoyagePlan& plan, const CaptainHistory& history);
Metric Risk(const VoyagePlan& plan);
Metric CaptainHistoryRisk(const VoyagePlan& plan, const CaptainHistory& history);
bool HasChina(const CaptainHistory& history);
Metric VoyageProfitFactor(const VoyagePlan& plan, const CaptainHistory& history);


int main()
{
    VoyagePlan plan {10, "west-indies"};
    CaptainHistory history = {
        {{0, "east-indies"}, 5},
        {{0, "west-indies"}, 15},
        {{0, "china"}, -2},
        {{0, "west-africa"}, 7}
    };

    const auto rating = Rating(plan, history);
}

std::string Rating(const VoyagePlan& plan, const CaptainHistory& history) {
    const auto profitFactor = VoyageProfitFactor(plan, history);
    const auto risk = Risk(plan);
    const auto captainHistoryRisk = CaptainHistoryRisk(plan, history);

    return (profitFactor * 3 > (risk + captainHistoryRisk * 2)) ? "A" : "B";
}

Metric Risk(const VoyagePlan& plan) {
    Metric result = 1;
    if (plan.length > 4) result += 2;
    if (plan.length > 8) result += plan.length - 8;
    if (plan.zone == "china" || plan.zone == "east-indies") {
        result += 4;
    }
    return std::max(result, 0u);
}

Metric CaptainHistoryRisk(const VoyagePlan& plan, const CaptainHistory& history) {
    Metric result = 1;
    if (history.length < 5) {
        result += 4;
    }
    result += history.filter(v => v.profit < 0).length;
    if (plan.zone === "china" && hasChina(history)) {
        result -= 2;
    }
    return std::max(result, 0u);
}

bool HasChina(const CaptainHistory& history) {
    return history.some(v => "china" === v.zone);
}

Metric VoyageProfitFactor(const VoyagePlan& plan, const CaptainHistory& history) {
    let result = 2;
    if (voyage.zone === "china") result += 1;
    if (voyage.zone === "east-indies") result += 1;
    if (voyage.zone === "china" && hasChina(history)) {
    result += 3;
    if (history.length > 10) result += 1;
    if (voyage.length > 12) result += 1;
    if (voyage.length > 18) result -= 1;
    }
    else {
    if (history.length > 8) result += 1;
    if (voyage.length > 14) result -= 1;
    }
    return result;
}