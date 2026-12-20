// ---------------------------------------------------------------------------
//  State-machine parser for the DiodeScout serial data format.
//  It detects BEGIN/END blocks, parses DATA lines, and builds a
//  MeasurementSeries from the incoming character stream.
//
//  - Call processReceivedChar() for each incoming character.
//  - If ParseResult::SeriesCompleted is returned, the current
//    series contains a fully parsed measurement sequence.
// ---------------------------------------------------------------------------

#pragma once

// Portable core module, no Qt dependencies.
#include "coredatatypes.h"
#include <string>
#include <string_view>

// ---------------------------------------------------------------------------
//  ParseResult:
//  Indicates the outcome of processing the latest input character.
// ---------------------------------------------------------------------------
enum class ParseResult
{
    Nothing,
    DataPointAdded,
    SeriesCompleted,
    ParseError
};

// ---------------------------------------------------------------------------
//  SerialParser:
//  State-machine parser for the DiodeScout serial data format.
// ---------------------------------------------------------------------------
class SerialParser
{
  private:
    // Validation limits used while parsing input data.
    static constexpr double VoltageRangeMin = 0.0;
    static constexpr double VoltageRangeMax = 50.0;
    static constexpr double CurrentRangeMin = 0.0;
    static constexpr double CurrentRangeMax = 50.0;
    static constexpr std::size_t MaxPointsCount = 100;
    static constexpr std::size_t MaxLineLength = 100;

  public:
    // Returns a read-only reference to the current measurement series.
    // The series is parser-owned and may change as parsing continues.
    const MeasurementSeries &currentSeries() const noexcept;

    // Returns DataPointAdded when a DATA line is parsed, SeriesCompleted when
    // END is received, ParseError on invalid input, or Nothing otherwise.
    ParseResult processReceivedChar(char c);

  private:
    // Internal parser state.
    enum class ParserState
    {
        Idle,
        ReceivingSeries
    };

    // Current state of the parser.
    ParserState state_ = ParserState::Idle;

    // The series currently being received.
    MeasurementSeries currentSeries_;

    // Buffer for the line currently being received.
    std::string lineBuffer_;

    // Processes a fully received line and updates the parser state.
    // Unrecognized lines are intentionally ignored in all parser states.
    ParseResult handleCompletedLine();

    // Extracts an XY data point and appends it to currentSeries_.
    ParseResult extractXYData(std::string_view data);

    // Returns a view of s without leading/trailing whitespace.
    std::string_view trim(std::string_view s);
};
