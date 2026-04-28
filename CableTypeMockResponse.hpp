#pragma once
#include <string>

namespace CableTypeMockResponses 
{

    // Generates a mock JSON response for a successfully created CableType.
    //Follows the schema including system-generated id and metadata.

    inline std::string created(const std::string& id = "uuid-1234-5678-90ab") 
    {
        return R"({
            "id": ")" + id + R"(",
            "metadata": {
                "created": "2026-04-27T14:30:00Z",
                "modified": "2026-04-27T14:30:00Z",
                "user": {
                    "id": "user-admin-01",
                    "name": "John Doe"
                }
            },
            "identifier": "XLPE-CU-001",
            "catid": "CAT-A-500",
            "diameter": {
                "published": {"value": 12.5, "unit": "mm"},
                "actual": {"value": 12.6, "unit": "mm"}
            },
            "conductor": {
                "number": 3,
                "size": {"value": 2.5, "unit": "mm2"}
            },
            "insulator": {
                "type": "XLPE",
                "shield": "Braid",
                "jacket": "PVC",
                "thickness": {"value": 0.8, "unit": "mm"}
            },
            "material": {
                "aluminum": 0.0,
                "copper": 150.5,
                "weight": {
                    "net": {"value": 200.0, "unit": "kg/km"},
                    "calculated": {"value": 205.0, "unit": "kg/km"}
                }
            },
            "currentPrice": {"value": 15.50, "unit": "USD"},
            "voltage": {"value": 1000.0, "unit": "V"},
            "rotationFrequency": {"value": 50.0, "unit": "m"},
            "manufacturer": {
                "id": "mfg-789",
                "name": "Global Cables Corp"
            },
            "properties": {
                "name": "Flame Retardant",
                "value": "Yes"
            },
            "customer": {
                "id": "cust-101",
                "code": "REEL-CORP"
            }
        })";
    }

    inline std::string createdLimited(const std::string& id = "uuid-1234-5678-90ab") 
    {
        return R"({
            "id": ")" + id + R"(",
            "metadata": {
                "created": "2026-04-27T14:30:00Z",
                "modified": "2026-04-27T14:30:00Z",
                "user": {
                    "id": "user-admin-01",
                    "name": "John Doe"
                }
            },
            "identifier": "XLPE-CU-001",
            "catid": ""
        })";
    }

    #include <string>


//Generates a mock JSON response for a list of CableTypes.
//Returns a paginated structure containing two dummy entities.
inline std::string listEntities() {
    return R"({
    "entities": [
        {
            "id": "uuid-1234-5678-90ab",
            "metadata": {
                "created": "2026-04-27T14:30:00Z",
                "modified": "2026-04-27T14:30:00Z",
                "user": {"id": "user-admin-01", "name": "John Doe"}
            },
            "identifier": "XLPE-CU-001",
            "catid": "CAT-A-500",
            "diameter": {
                "published": {"value": 12.5, "unit": "mm"},
                "actual": {"value": 12.6, "unit": "mm"}
            },
            "conductor": {"number": 3, "size": {"value": 2.5, "unit": "mm2"}},
            "insulator": {
                "type": "XLPE",
                "shield": "Braid",
                "jacket": "PVC",
                "thickness": {"value": 0.8, "unit": "mm"}
            },
            "material": {
                "aluminum": 0.0,
                "copper": 150.5,
                "weight": {
                    "net": {"value": 200.0, "unit": "kg/km"},
                    "calculated": {"value": 205.0, "unit": "kg/km"}
                }
            },
            "currentPrice": {"value": 15.50, "unit": "USD"},
            "voltage": {"value": 1000.0, "unit": "V"},
            "rotationFrequency": {"value": 50.0, "unit": "m"},
            "manufacturer": {"id": "mfg-789", "name": "Global Cables Corp"},
            "properties": {"name": "Flame Retardant", "value": "Yes"},
            "customer": {"id": "cust-101", "code": "REEL-CORP"}
        },
        {
            "id": "uuid-9876-5432-10fe",
            "metadata": {
                "created": "2026-04-28T09:15:00Z",
                "modified": "2026-04-28T09:15:00Z",
                "user": {"id": "user-admin-01", "name": "John Doe"}
            },
            "identifier": "XLPE-CU-002",
            "catid": "CAT-A-600",
            "diameter": {
                "published": {"value": 14.2, "unit": "mm"},
                "actual": {"value": 14.4, "unit": "mm"}
            },
            "conductor": {"number": 4, "size": {"value": 4.0, "unit": "mm2"}},
            "insulator": {
                "type": "XLPE",
                "shield": "Foil",
                "jacket": "LSZH",
                "thickness": {"value": 1.0, "unit": "mm"}
            },
            "material": {
                "aluminum": 0.0,
                "copper": 210.0,
                "weight": {
                    "net": {"value": 310.0, "unit": "kg/km"},
                    "calculated": {"value": 315.0, "unit": "kg/km"}
                }
            },
            "currentPrice": {"value": 22.75, "unit": "USD"},
            "voltage": {"value": 1000.0, "unit": "V"},
            "rotationFrequency": {"value": 12.0, "unit": "w"},
            "manufacturer": {"id": "mfg-789", "name": "Global Cables Corp"},
            "properties": {"name": "UV Resistant", "value": "High"},
            "customer": {"id": "cust-101", "code": "REEL-CORP"}
        }
    ],
    "total": 2,
    "page": 2
})";
}


} // namespace CableTypeMockResponses