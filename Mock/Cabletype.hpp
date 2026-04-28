#pragma once
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;


// Reusable structure for fields containing a value and a unit.
// Used for diameter, size, thickness, weight, price, voltage, and frequency.
struct Measurement {
    double      value;
    std::string unit;

    // Helper to convert to JSON object
    json toJson() const {
        return json{{"value", value}, {"unit", unit}};
    }
};


// Comprehensive data model for the CableType request body.
struct CableType {
    std::string identifier;
    std::string catid;

    struct {
        Measurement published;
        Measurement actual;
    } diameter;

    struct {
        int         number;
        Measurement size;
    } conductor;

    struct {
        std::string type;
        std::string shield;
        std::string jacket;
        Measurement thickness;
    } insulator;

    struct {
        double      aluminum;
        double      copper;
        struct {
            Measurement net;
            Measurement calculated;
        } weight;
    } material;

    Measurement currentPrice;
    Measurement voltage;
    Measurement rotationFrequency; // Note: restricted to units 'd', 'w', or 'm'

    struct {
        std::string id;
        std::string name;
    } manufacturer;

    struct {
        std::string name;
        std::string value;
    } properties;

    struct {
        std::string id;
        std::string code;
    } customer;

    // Serializes the entire structure into a JSON string for the POST body.
    std::string toJson() const {
        json j;
        j["identifier"] = identifier;
        j["catid"]      = catid;
        
        j["diameter"] = {
            {"published", diameter.published.toJson()},
            {"actual",    diameter.actual.toJson()}
        };

        j["conductor"] = {
            {"number", conductor.number},
            {"size",   conductor.size.toJson()}
        };

        j["insulator"] = {
            {"type",      insulator.type},
            {"shield",    insulator.shield},
            {"jacket",    insulator.jacket},
            {"thickness", insulator.thickness.toJson()}
        };

        j["material"] = {
            {"aluminum", material.aluminum},
            {"copper",   material.copper},
            {"weight", {
                {"net",        material.weight.net.toJson()},
                {"calculated", material.weight.calculated.toJson()}
            }}
        };

        j["currentPrice"]      = currentPrice.toJson();
        j["voltage"]           = voltage.toJson();
        j["rotationFrequency"] = rotationFrequency.toJson();

        j["manufacturer"] = {{"id", manufacturer.id}, {"name", manufacturer.name}};
        j["properties"]   = {{"name", properties.name}, {"value", properties.value}};
        j["customer"]     = {{"id", customer.id}, {"code", customer.code}};

        return j.dump();
    }
};


// Provides a valid CableType object based on the "Happy Day" scenario.
inline CableType validCableType() {
    return CableType{
        .identifier = "XLPE-CU-001",
        .catid      = "CAT-A-500",
        .diameter = {
            .published = {12.5, "mm"},
            .actual    = {12.6, "mm"}
        },
        .conductor = {
            .number = 3,
            .size   = {2.5, "mm2"}
        },
        .insulator = {
            .type      = "XLPE",
            .shield    = "Braid",
            .jacket    = "PVC",
            .thickness = {0.8, "mm"}
        },
        .material = {
            .aluminum = 0.0,
            .copper   = 150.5,
            .weight = {
                .net        = {200.0, "kg/km"},
                .calculated = {205.0, "kg/km"}
            }
        },
        .currentPrice      = {15.50, "USD"},
        .voltage           = {1000.0, "V"},
        .rotationFrequency = {50.0, "m"}, // Using 'm' for months per requirements
        .manufacturer = {"mfg-789", "Global Cables Corp"},
        .properties   = {"Flame Retardant", "Yes"},
        .customer     = {"cust-101", "REEL-CORP"}
    };
}
// Provides a valid CableType object with only required field based on the "Happy Day" scenario.
inline CableType validLimitedCableType() 
{
    return CableType{
        .identifier = "XLPE-CU-001",
        .catid      = "",
        .diameter = {
            .published = {0.0, ""},
            .actual    = {0.0, ""} 
        },
        .conductor = {
            .number = 0,
            .size   = {0.0, ""}
        },
        .insulator = {
            .type      = "",
            .shield    = "",
            .jacket    = "",
            .thickness = {0.0, ""}
        },
        .material = {
            .aluminum = 0.0,
            .copper   = 0.0,
            .weight = {
                .net        = {0.0, ""},
                .calculated = {0.0, ""} 
            }
        },
        .currentPrice      = {0.0, ""},
        .voltage           = {0.0, ""},
        .rotationFrequency = {0.0, ""},
        .manufacturer = {"", ""},
        .properties   = {"", ""},
        .customer     = {"", ""} 
    };
}