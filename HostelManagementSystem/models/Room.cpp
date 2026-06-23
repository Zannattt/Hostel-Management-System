#include "Room.h"

Room::Room()
    : m_roomNumber(""), m_type(RoomType::Single), m_capacity(1), m_occupiedSeats(0)
{}

Room::Room(const QString& roomNumber, RoomType type, int capacity)
    : m_roomNumber(roomNumber), m_type(type), m_capacity(capacity), m_occupiedSeats(0)
{}

QString Room::getRoomTypeString() const {
    switch (m_type) {
        case RoomType::Single: return "Single";
        case RoomType::Double: return "Double";
        case RoomType::Triple: return "Triple";
        case RoomType::Quad:   return "Quad";
    }
    return "Unknown";
}

QString Room::getStatusString() const {
    if (m_occupiedSeats == 0)           return "Empty";
    if (m_occupiedSeats < m_capacity)   return "Partial";
    return "Full";
}
