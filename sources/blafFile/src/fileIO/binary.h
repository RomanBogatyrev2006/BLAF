// (fileIO\binary.h) This file is part of BLAF File I/O module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFFILE_FILEIO_BINARY_H
#define BLAFFILE_FILEIO_BINARY_H

namespace BLAF
{
	/**	@name Write methods
	*	@{
	*/

	/** @brief Write 8 Bit Integer data to binary file.
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteInt8(std::ostream& stream,	int8_t data);

	/** @brief Write 8 Bit Unsigned Integer data to binary file.
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteUInt8(std::ostream& stream,	uint8_t data);


	/** @brief Write 16 Bit Integer data to binary file.
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteInt16(std::ostream& stream,	int16_t data);

	/** @brief Write 16 Bit Unsigned Integer data to binary file.
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteUInt16(std::ostream& stream,	uint16_t data);


	/** @brief Write 32 Bit Integer data to binary file.
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteInt32(std::ostream& stream,	int32_t data);

	/** @brief Write 32 Bit Unsigned Integer data to binary file.
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteUInt32(std::ostream& stream,	uint32_t data);


	/** @brief Write 64 Bit Integer data to binary file.
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteInt64(std::ostream& stream,	int64_t data);

	/** @brief Write 64 Bit Unsigned Integer data to binary file.
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteUInt64(std::ostream& stream,	uint64_t data);
	

	/**	@brief Write Float data to binary file. (Writes 32 Bit Integer)
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteFloat(std::ostream& stream,	float data);


	/**	@brief Write Double data to binary file. (Writes 64 Bit Integer)
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteDouble(std::ostream& stream,	double data);
	

	/**	@brief Write Bool data to binary file. (Writes 8 Bit Integer)
	*
	*	@param stream - Output stream of binary file.
	*
	*	@param data - Data to write.
	*
	*	@return True if data written successfully. Otherwise False.
	*/
	bool WriteBool(std::ostream& stream,	bool data);


	//bool WriteChar(std::ostream& stream,	const char data[]);	// DO NOT USE IT OR UNCOMMENT IT!

	/** @} */


	/**	@name Read methods
	*	@{
	*/

	/** @brief Read 8 Bit Integer data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return 8 Bit Integer data.
	*/
	int8_t ReadInt8(std::istream& stream);

	/** @brief Read 8 Bit Unsigned Integer data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return 8 Bit Unsigned Integer data.
	*/
	uint8_t ReadUInt8(std::istream& stream);


	/** @brief Read 16 Bit Integer data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return 16 Bit Integer data.
	*/
	int16_t ReadInt16(std::istream& stream);

	/** @brief Read 16 Bit Unsigned Integer data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return 16 Bit Unsigned Integer data.
	*/
	uint16_t ReadUInt16(std::istream& stream);


	/** @brief Read 32 Bit Integer data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return 32 Bit Integer data.
	*/
	int32_t ReadInt32(std::istream& stream);

	/** @brief Read 32 Bit Unsigned Integer data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return 32 Bit Unsigned Integer data.
	*/
	uint32_t ReadUInt32(std::istream& stream);


	/** @brief Read 64 Bit Integer data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return 64 Bit Integer data.
	*/
	int64_t ReadInt64(std::istream& stream);

	/** @brief Read 64 Bit Unsigned Integer data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return 64 Bit Unsigned Integer data.
	*/
	uint64_t ReadUInt64(std::istream& stream);


	/**	@brief Read Float data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return Float data.
	*/
	float ReadFloat(std::istream& stream);


	/**	@brief Read Double data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return Double data.
	*/
	double ReadDouble(std::istream& stream);


	/**	@brief Read Bool data from binary file.
	*
	*	@param stream - Input stream of binary file.
	*
	*	@return Bool data.
	*/
	bool ReadBool(std::istream& stream);

	/** @} */

}

#endif
