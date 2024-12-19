# Medical Center Triage System
#### Developed by: Rahul Krishna Vihar Anilkumar
#### Date: March 10, 2024

## Overview
A C++ console application that simulates a hospital emergency room triage system using a priority-based queue. The system manages patient intake and processing based on ailment severity, time sensitivity, and contagiousness levels.

## Features
- Add new patients with multiple ailments
- Process patients based on calculated priority scores
- View current patient queue
- Track processed patient history
- Save/load queue data to/from CSV files
- Priority-based queuing system that considers:
  - Ailment severity (0-10)
  - Time sensitivity (0-10)
  - Contagiousness level (0-10)

## Technical Implementation
### Core Components
- **Patient Class**: Manages patient information and associated ailments
- **Ailment Class**: Represents medical conditions with severity metrics
- **PriorityQueue Class**: Template-based implementation for priority ordering
- **LinkedList Class**: Custom doubly-linked list implementation

### Priority Calculation
Priority scores are calculated using the formula:
```
Priority = (Severity × Time Sensitivity) + Contagiousness
```

## File Structure
```
├── src/
│   ├── main.cpp           # Main program entry point
│   ├── triage.cpp         # Core triage system implementation
│   ├── triage.hpp         # Triage system header
│   ├── Patient.cpp        # Patient class implementation
│   ├── Patient.h          # Patient class header
│   ├── Ailment.cpp        # Ailment class implementation
│   ├── Ailment.h          # Ailment class header
│   ├── PriorityQueue.h    # Priority queue template class
│   └── LinkedList.h       # Linked list template class
└── data/
    └── patients.csv       # Sample patient data file
```

## Build Instructions
1. Clone the repository
2. Open the solution in Visual Studio
3. Build the solution (Ctrl + Shift + B)
4. Run the program (F5)

## Usage Guide
1. Start the program
2. Select from the following menu options:
   - 1: Add Patient
   - 2: Process Next Patient
   - 3: Display Queue
   - 4: View History
   - 5: Load Queue
   - 6: Save Queue
   - 0: Exit

### Adding a Patient
1. Enter patient name
2. Add ailments:
   - Enter ailment name
   - Specify severity (0-10)
   - Specify time criticality (0-10)
   - Specify contagiousness (0-10)
3. Press Enter with blank ailment to finish

### CSV File Format
```csv
PatientName,NumberOfAilments,AilmentName,Severity,TimeSensitivity,Contagiousness
```
Example:
```csv
Andy Wing,1,Heart Attack,7,6,1
Daniel Maclam,2,Flu,5,3,6,Small Pox,10,10,10
```

## Dependencies
- C++17 or higher
- Visual Studio 2019 or higher

## Notes
- The system maintains two queues:
  - Active patient queue (priority-based)
  - Historical record of processed patients
- Priority is dynamically calculated based on all patient ailments
- CSV files can be used for data persistence between sessions

## License
This project is part of academic coursework and subject to institutional policies.
