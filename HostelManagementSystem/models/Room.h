#pragma once
#include <QString>

enum class RoomType { Single, Double, Triple, Quad };

class Room {
public:
    Room();
    Room(const QString& roomNumber, RoomType type, int capacity);

    QString getRoomNumber()  const { return m_roomNumber; }
    RoomType getRoomType()   const { return m_type; }
    int getCapacity()        const { return m_capacity; }
    int getOccupiedSeats()   const { return m_occupiedSeats; }
    int getAvailableSeats()  const { return m_capacity - m_occupiedSeats; }
    bool isAvailable()       const { return m_occupiedSeats < m_capacity; }

    void setRoomNumber(const QString& r) { m_roomNumber = r; }
    void setRoomType(RoomType t)         { m_type = t; }
    void setCapacity(int c)              { m_capacity = c; }
    void setOccupiedSeats(int o)         { m_occupiedSeats = o; }
    void incrementOccupied()             { if (m_occupiedSeats < m_capacity) m_occupiedSeats++; }
    void decrementOccupied()             { if (m_occupiedSeats > 0) m_occupiedSeats--; }

    QString getRoomTypeString() const;
    QString getStatusString()   const;

private:
    QString  m_roomNumber;
    RoomType m_type;
    int      m_capacity;
    int      m_occupiedSeats;
};
