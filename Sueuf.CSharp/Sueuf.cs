namespace System
{
	/// <summary>
	/// SUEUF - Simple Unique Extensible Unicode Format
	/// </summary>
	/// 
	/// <remarks>
	/// Every non-last byte in a symbol sequence has highest bit set to 1; in the last byte it is set to 0:
	/// 
	/// | 1xxxxxxx | 1xxxxxxx | ... | 1xxxxxxx | 0xxxxxxx |
	/// 
	/// There is no limit on symbol sequence length. In this realization 32-bit unsigned integer is used to operate
	/// with symbol code. In a future it can be extended to 64-bit integer or longer.
	/// 
	/// Network byte order: highest byte is in the first cell of memory.
	/// 
	/// Low 7 bits ("xxxxxxx") of Sueuf byte is called "payload".
	/// 
	/// Payload of first byte in Sueuf symbol multibyte sequence MUST always be non-zero.
	/// That is necessary for the most compact presentation of symbol code.
	/// That is necessary for estimating the actual length of symbol code in algorithm.
	/// 
	/// This encoding is equal to ASCII for symbols with code length up to 7 bits - UTF-8 has the same.
	/// 
	/// In comparison with UTF-8:
	/// 
	/// 1) Sueuf is more economic even for two-bytes symbols (14 bits of payload instead 11 in UTF-8);
	/// 
	/// 2) Sueuf algorithm is simple;
	/// 
	/// 3) Sueuf symbols can be extended without any problems of compatibility with already written strings.
	///    There is no need of creating new encoding when space of UTF-8 will be out.
	/// 
	/// null-termination of Sueuf string does the same single zero byte.
	/// 
	/// Checking for null-termination is a little bit more complicated. Single zero byte can be last byte of
	/// multibyte Sueuf symbol sequence. So, you have to check previous byte - it must have 0 in the highest bit.
	/// Or it can be first byte of the string.
	/// 
	/// To ensure null-termination of undetermined input Sueuf string you should put 2 (two) zero bytes after
	/// string.
	/// 
	/// Restricting of Sueuf symbol multibyte sequence length in standards is prohibited.
	/// Actual maximal symbol length is defined by actual Unicode table size.
	/// 
	/// Word [Sueuf] is sound of relief. That means simplification of Unicode encoding.
	/// </remarks>
	public
	static
	class
	Sueuf
	{
		/// <summary>
		/// Byte of Sueuf
		/// </summary>
		private
		static
		class
		Byte
		{
			/// <summary>
			/// Bits of payload in Sueuf byte
			/// </summary>
			public
			const
			byte
			Bits_Of_Payload =
			7;




			/// <summary>
			/// Sueuf byte payload mask - low 7 bits of byte is payload
			/// </summary>
			public
			const
			byte
			Payload_Mask =
			0x7F;




			/// <summary>
			/// Mask of the highest bit of Sueuf byte
			/// </summary>
			public
			const
			byte
			Highest_Bit_Mask =
			0x80;




			/// <summary>
			/// Byte with highest bit set to one.
			/// Low 7 bits are set to zeros.
			/// </summary>
			public
			const
			byte
			Highest_Bit_One =
			0x80;




			/// <summary>
			/// Returns true, if highest bit of Sueuf byte is zero.
			/// Returns false, if highest bit of Sueuf byte is one.
			/// </summary>
			public
			static
			bool
			Highest_Bit_Is_Zero(byte Byte)
			{
				return
				(Byte & Highest_Bit_Mask) == 0;
			}




			/// <summary>
			/// Returns true, if highest bit of Sueuf byte is one.
			/// Returns false, if highest bit of Sueuf byte is zero.
			/// </summary>
			public
			static
			bool
			Highest_Bit_Is_One(byte Byte)
			{
				return
				(Byte & Highest_Bit_Mask) != 0;
			}
		}




		/// <summary>
		/// UTF-16
		/// </summary>
		private
		static
		class
		Utf_16
		{
			/// <summary>
			/// Maximal code value that UTF-16 can represent
			/// </summary>
			public
			const
			UInt32
			Maximal_Code_Value =
			0x10FFFF;




			/// <summary>
			/// UTF-16 surrogate pair
			/// </summary>
			public
			static
			class
			Surrogate_Pair
			{
				/// <summary>
				/// UTF-16 surrogate pair diapason begin
				/// </summary>
				public
				const
				UInt16
				Diapason_Begin =
				0xD800;




				/// <summary>
				/// UTF-16 surrogate pair diapason end
				/// </summary>
				public
				const
				UInt16
				Diapason_End =
				0xDFFF;




				/// <summary>
				/// Offset that is used in code representation in surrogate pair
				/// </summary>
				/// 
				/// <remarks>
				/// Surrogate pair contains code that is offset from this value.
				/// Codes lower this value are represented by single UTF-16 symbol.
				/// There is no sense to keep this offset in surrogate pair - it takes bit place.
				/// </remarks>
				public
				const
				UInt32
				Code_Offset =
				0x10000;




				/// <summary>
				/// UTF-16 surrogate pair symbol
				/// </summary>
				public
				static
				class
				Symbol
				{
					/// <summary>
					/// Bits of payload in UTF-16 surrogate pair symbol
					/// </summary>
					public
					const
					byte
					Bits_Of_Payload =
					10;




					/// <summary>
					/// Payload mask of UTF-16 surrogate pair symbol - low 10 bits of UTF-16 symbol is payload
					/// </summary>
					public
					const
					UInt16
					Payload_Mask =
					0x03FF;




					/// <summary>
					/// UTF-16 surrogate pair high symbol
					/// </summary>
					public
					static
					class
					High
					{
						/// <summary>
						/// UTF-16 surrogate pair high symbol diapason begin
						/// </summary>
						public
						const
						UInt16
						Diapason_Begin =
						0xD800;




						/// <summary>
						/// UTF-16 surrogate pair high symbol diapason end
						/// </summary>
						public
						const
						UInt16
						Diapason_End =
						0xDBFF;
					}




					/// <summary>
					/// UTF-16 surrogate pair low symbol
					/// </summary>
					public
					static
					class
					Low
					{
						/// <summary>
						/// UTF-16 surrogate pair low symbol diapason begin
						/// </summary>
						public
						const
						UInt16
						Diapason_Begin =
						0xDC00;




						/// <summary>
						/// UTF-16 surrogate pair low symbol diapason end
						/// </summary>
						public
						const
						UInt16
						Diapason_End =
						0xDFFF;
					}
				}
			}
		}




		/// <summary>
		/// Returns length of Sueuf string - TODO
		/// </summary>
		/// 
		/// <remarks>
		/// TODO: перевести код в C#
		/// </remarks>
		unsafe
		public
		static
		uint
		Length_In_Bytes(byte * Sueuf_String)
		{
			byte *
			Current_Pointer =
			Sueuf_String;




			byte
			Current_Byte =
			*Current_Pointer;




			// If first byte of Sueuf string is 0 - that is null-terminating character

			if (Current_Byte == 0)
			{
				return
				0;
			}




			// Move to the second byte

			Current_Pointer++;




			while (true)
			{
				Current_Byte =
				*Current_Pointer;




				// If current byte is 0 -
				// it can be last zero byte of multibyte symbol sequence
				// or it can be null-terminating character

				if (Current_Byte == 0)
				{
					byte Previous_Byte = *(Current_Pointer - 1);

					// If highest bit of previous byte is 0 -
					// previous byte is last byte of multibyte symbol sequence.
					// That means current zero byte is null-terminating character.

					if (Sueuf.Byte.Highest_Bit_Is_Zero(Previous_Byte))
					{
						break;
					}
				}




				// Move to the next byte

				Current_Pointer++;
			}




			uint Length = (Current_Pointer - Sueuf_String);

			return Length;
		}
	}
}
