// (fileIO\platform\binary_WIN32.cpp) This file is part of BLAF File I/O module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifdef BLAF_TARGET_WINDOWS

#include <fileIO/binary.h>

namespace BLAF
{
	// Write 8 Bit Integer data to binary file.
	bool WriteInt8(std::ostream& stream, int8_t data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(int8_t));
		return static_cast<bool>(stream);
	}

	// Write 8 Bit Unsigned Integer data to binary file.
	bool WriteUInt8(std::ostream& stream, uint8_t data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(uint8_t));
		return static_cast<bool>(stream);
	}

	// Write 16 Bit Integer data to binary file.
	bool WriteInt16(std::ostream& stream, int16_t data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(int16_t));
		return static_cast<bool>(stream);
	}

	// Write 16 Bit Unsigned Integer data to binary file.
	bool WriteUInt16(std::ostream& stream, uint16_t data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(uint16_t));
		return static_cast<bool>(stream);
	}

	// Write 32 Bit Integer data to binary file.
	bool WriteInt32(std::ostream& stream, int32_t data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(int32_t));
		return static_cast<bool>(stream);
	}

	// Write 32 Bit Unsigned Integer data to binary file.
	bool WriteUInt32(std::ostream& stream, uint32_t data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(uint32_t));
		return static_cast<bool>(stream);
	}

	// Write 64 Bit Integer data to binary file.
	bool WriteInt64(std::ostream& stream, int64_t data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(int64_t));
		return static_cast<bool>(stream);
	}

	// Write 64 Bit Unsigned Integer data to binary file.
	bool WriteUInt64(std::ostream& stream, uint64_t data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(uint64_t));
		return static_cast<bool>(stream);
	}

	// Write Float data to binary file.
	bool WriteFloat(std::ostream& stream, float data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(float));
		return static_cast<bool>(stream);
	}

	// Write Double data to binary file.
	bool WriteDouble(std::ostream& stream, double data)
	{
		stream.write(reinterpret_cast<const char*>(&data), sizeof(double));
		return static_cast<bool>(stream);
	}

	// Write Bool data to binary file.
	bool WriteBool(std::ostream& stream, bool data)
	{
		uint8_t value = data ? 1 : 0;
		stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
		return static_cast<bool>(stream);
	}



	// Read 8 Bit Integer data from binary file.
	int8_t ReadInt8(std::istream& stream)
	{
		int8_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(int8_t));
		return data;
	}

	// Read 8 Bit Unsigned Integer data from binary file.
	uint8_t ReadUInt8(std::istream& stream)
	{
		uint8_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(uint8_t));
		return data;
	}

	// Read 16 Bit Integer data from binary file.
	int16_t ReadInt16(std::istream& stream)
	{
		int16_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(int16_t));
		return data;
	}

	// Read 16 Bit Unsigned Integer data from binary file.
	uint16_t ReadUInt16(std::istream& stream)
	{
		uint16_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(uint16_t));
		return data;
	}

	// Read 32 Bit Integer data from binary file.
	int32_t ReadInt32(std::istream& stream)
	{
		int32_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(int32_t));
		return data;
	}

	// Read 32 Bit Unsigned Integer data from binary file.
	uint32_t ReadUInt32(std::istream& stream)
	{
		uint32_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(uint32_t));
		return data;
	}

	// Read 64 Bit Integer data from binary file.
	int64_t ReadInt64(std::istream& stream)
	{
		int64_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(int64_t));
		return data;
	}

	// Read 64 Bit Unsigned Integer data from binary file.
	uint64_t ReadUInt64(std::istream& stream)
	{
		uint64_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(uint64_t));
		return data;
	}

	// Read Float data from binary file.
	float ReadFloat(std::istream& stream)
	{
		float data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(float));
		return data;
	}

	// Read Double data from binary file.
	double ReadDouble(std::istream& stream)
	{
		double data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(double));
		return data;
	}

	// Read Bool data from binary file.
	bool ReadBool(std::istream& stream)
	{
		uint8_t data = 0;
		stream.read(reinterpret_cast<char*>(&data), sizeof(uint8_t));
		return data != 0;
	}

}

#endif
