<!-- ?? Enterprise PDF Suite
Entity Relationship Design (ERD) + Phase Architecture Plan
1?? System Overview

This desktop offline PDF suite consists of:

WPF UI (Presentation Layer)

Application Layer (C# Core)

Native Bridge (Interop Layer)

Native PDF Engine (C++ + MuPDF)

File System Storage

The system is layered and strictly separated.

2?? High-Level Component ERD
User
  �
  ?
UI Layer (WPF - MVVM)
  �
  ?
Application Layer (C# Core Services)
  �
  ?
Native Bridge (P/Invoke)
  �
  ?
Native Engine (C++ Wrapper)
  �
  ?
MuPDF Engine
  �
  ?
File System (PDF Files)

3?? Core Domain Entities
3.1 Document

Represents a loaded PDF document.

Field	Type	Description
DocumentId	GUID	Unique ID
FilePath	string	Location on disk
PageCount	int	Total pages
IsModified	bool	Tracks unsaved changes
Metadata	DocumentMetadata	PDF metadata
Pages	List<Page>	Page collection

Relationship:

Document 1 ? N Pages

Document 1 ? 1 Metadata

3.2 Page

Represents a single PDF page.

Field	Type	Description
PageNumber	int	Index
Width	float	Page width
Height	float	Page height
Rotation	int	Rotation angle
Elements	List<PageElement>	Page objects

Relationship:

Page 1 ? N PageElements

3.3 PageElement (Abstract)

Base entity for all objects placed on page.

Field	Type
ElementId	GUID
PositionX	float
PositionY	float
Width	float
Height	float
ZIndex	int

Inheritance:

PageElement
 +-- TextElement
 +-- ImageElement
 +-- VectorElement
 +-- AnnotationElement
 +-- FormElement

3.4 TextElement
Field	Type
Content	string
FontName	string
FontSize	float
Color	string
IsEmbedded	bool
3.5 ImageElement
Field	Type
ImageId	GUID
ResolutionDPI	int
CompressionType	string
OriginalFormat	string
3.6 VectorElement

Represents logos, symbols, shapes.

Field	Type
PathData	string
StrokeColor	string
FillColor	string
3.7 DocumentMetadata
Field	Type
Title	string
Author	string
Creator	string
CreationDate	DateTime
ModifiedDate	DateTime
4?? Service Layer ERD
4.1 IPdfService
IPdfService
 +-- MergeDocuments()
 +-- SplitDocument()
 +-- RenderPage()
 +-- AddText()
 +-- AddImage()
 +-- ReplaceImage()
 +-- ResizePage()
 +-- RotatePage()
 +-- ExtractText()
 +-- SaveDocument()


Implementation:

NativePdfService ? uses NativeBridge

5?? Native Layer ERD (C++)
5.1 PdfEngine (Core Class)

Responsibilities:

Load document

Modify document

Render page

Save document

Relationships:

PdfEngine
 +-- fz_context (MuPDF)
 +-- fz_document
 +-- fz_page


No STL types cross boundary.

6?? Phase-by-Phase Development Plan
********************************************************************************************************

### PHASE 1 � Foundation (Core Operations)
          Features

          Load PDF

          Render page preview

          Merge PDFs

          Split PDFs

          Rotate pages

          Image ? PDF conversion

          Entities Used

          Document

          Page

          Native API Surface
          pdf_open()
          pdf_close()
          pdf_render_page()
          pdf_merge()
          pdf_split()
          pdf_rotate()
          pdf_save()


          Goal:
          Stable rendering + safe file manipulation.

          No deep editing yet.
**************************************************************************************************************************************************************************
###  PHASE 2 � Content Overlay Editing
          Features

          Add text

          Add image/logo

          Watermark

          Page resizing

          Extract text

          Extract images

          Entities Activated

          TextElement

          ImageElement

          VectorElement

          Native Additions:

          pdf_add_text()
          pdf_add_image()
          pdf_resize_page()
          pdf_extract_text()
          pdf_extract_images()


          Goal:
          Non-destructive overlay editing.

          Low corruption risk.

###  PHASE 3 � Structural Editing
          Features

          Replace image

          Delete element

          Move element

          Basic text replacement

          Annotation system

          Entities Activated:

          AnnotationElement

          Editable PageElement

          Native Additions:

          pdf_replace_image()
          pdf_delete_object()
          pdf_modify_text()


          Risk Level:
          Medium�High

          Requires careful object stream rewriting.
-----------------------------------------------------------------------------------------------------------------------------
###  PHASE 4 � Advanced Enterprise Features
  Features

  Digital signatures

  Encryption

  Password protection

  Redaction

  Metadata editing

  Bookmark editing

  Incremental save

  Entities Added:

  SignatureEntity

  EncryptionSettings

  BookmarkNode

  Native Additions:

  pdf_sign()
  pdf_encrypt()
  pdf_redact()
  pdf_set_metadata()

###  PHASE 5 � Professional Editing Layer
  Features

  Drag & drop object editing

  Bounding box detection

  Smart layout preservation

  Font substitution engine

  Advanced compression tuning

  This phase turns tool into full Acrobat competitor.

  High complexity.
  Requires coordinate mapping system.

  7?? Memory Ownership Rules (Critical)
  Layer	Owns Memory
  C++	Allocates & frees native buffers
  C#	Never frees native memory directly
  Bridge	Marshals only
  8?? Threading Model

  Each PDF operation uses isolated engine instance

  No global state

  UI calls async tasks

  Native engine avoids shared mutable state

  9?? Versioning Strategy

  Native DLL exposes:

  pdf_get_version()
  pdf_get_api_version()


  Prevent mismatch between UI and engine.

  ?? Long-Term Architecture Stability Principles

  UI never manipulates PDF internals.

  Native API surface remains minimal and stable.

  Add features by expanding engine, not bypassing abstraction.

  All file modifications validated before save.

  Logging in both layers.

  ?? Final System Vision

  At completion of all phases, system supports:

  Full PDF creation

  Visual editing

  Content manipulation

  Enterprise security

  High-performance rendering

  Offline operation

  Long-term maintainability

  11️⃣ Native ABI Layer Design (C Boundary Contract)

  The system uses a strict C ABI boundary between:

  Managed Layer (C#)

  Native Layer (C++ Wrapper + MuPDF)

  This boundary must remain stable across versions.

  11.1 ABI Design Principles

  ABI must be pure C (not C++).

  No STL types across boundary.

  No C++ exceptions cross boundary.

  No ownership ambiguity.

  All structs must be POD (Plain Old Data).

  Struct packing must be explicitly defined.

  Versioning must be enforced at runtime.

  Calling convention must be fixed.

  11.2 Calling Convention

  All exported functions use:

  extern "C" __declspec(dllexport)


  Calling convention:

  __cdecl


  C# side:

  [DllImport("PdfSuite.Native.dll", CallingConvention = CallingConvention.Cdecl)]


  This must never change once released.

  11.3 ABI Versioning Strategy

  Define version macros:

  #define PDF_ENGINE_API_VERSION 1
  #define PDF_ENGINE_ABI_VERSION 1


  Export:

  extern "C" __declspec(dllexport)
  int pdf_get_abi_version();

  extern "C" __declspec(dllexport)
  int pdf_get_api_version();


  C# checks version at startup.

  If mismatch → application refuses to run.
 ********************************************************************************************************************************
### 11.4 Exported ABI Surface (Phase 1)

Example minimal ABI:

int pdf_open(const char* path, void** document_handle);
int pdf_close(void* document_handle);
int pdf_render_page(void* document_handle,
                    int page_number,
                    unsigned char** buffer,
                    int* width,
                    int* height);
int pdf_merge(const char* file1,
              const char* file2,
              const char* output);
int pdf_save(void* document_handle);
void pdf_free_buffer(unsigned char* buffer);
const char* pdf_get_last_error();


Rules:

document_handle is opaque pointer.

C# must never dereference it.

Memory allocated in C++ must be freed using exported function.

11.5 Opaque Handle Pattern (Critical)

Instead of exposing internal objects:

void* document_handle;


Internally:

struct PdfDocument {
    fz_context* ctx;
    fz_document* doc;
};


C++ casts internally.

C# sees only IntPtr.

This protects internal engine structure from ABI breakage.

11.6 Error Handling Contract

All functions return:

0  → success
!=0 → failure


Error details retrieved using:

const char* pdf_get_last_error();


Error storage rules:

Thread-local error buffer

Never return pointer to temporary memory

Lifetime guaranteed until next call

11.7 Memory Ownership Rules (ABI Level)
Resource	Allocated By	Freed By
Document handle	C++	pdf_close
Image buffer	C++	pdf_free_buffer
Strings returned	C++	pdf_free_string
Input strings	C#	Managed by CLR

Golden Rule:

Memory must be freed by the same layer that allocated it.

11.8 Struct Packing Rules

If structs are exported:

#pragma pack(push, 1)
typedef struct {
    int width;
    int height;
    float dpi;
} PdfImageInfo;
#pragma pack(pop)


C# must match layout exactly:

[StructLayout(LayoutKind.Sequential, Pack = 1)]


Never change struct layout after release.

If change needed → create new struct version.

11.9 Thread Safety Contract

ABI must define:

Engine is NOT globally shared.

Each document_handle is isolated.

No global static state.

All errors are thread-local.

Optional:

int pdf_is_thread_safe();

11.10 API Evolution Strategy

Never remove functions.
Never change function signatures.

Instead:

Add new function with suffix _v2

Or bump ABI version

Example:

int pdf_render_page_v2(...);


Old function remains for compatibility.

Enterprise principle:
ABI is permanent once shipped.

12️⃣ Binary Compatibility Strategy

Once version 1 is released:

You must guarantee:

Same calling convention

Same struct layout

Same export names

Same pointer sizes (x64 only recommended)

Recommendation:

Support only x64.

Do NOT support x86.
Avoid dual-architecture complexity.

13️⃣ Security Boundaries

Native layer must:

Validate all input paths

Validate page numbers

Guard against buffer overflows

Prevent null dereference

Catch all exceptions internally

Never allow crash to bubble to C#.

14️⃣ Logging Boundary

Native:

pdf_set_logger(callback_function)


C# registers logging callback.

Allows unified logging across layers.

15️⃣ Future-Proofing Strategy

Reserve extension mechanism:

int pdf_execute_command(const char* command_json);


Allows advanced features without ABI break.

Optional but powerful.

🧠 Why This Matters

Because in enterprise software:

Your ABI layer becomes your contract.

Once customers deploy,
you cannot break that contract.

The ABI is more important than your UI.

🏁 Final Architecture With ABI Included
WPF UI
   ↓
Application Layer (C#)
   ↓
Native Bridge (P/Invoke)
   ↓
C ABI Layer  ← (STABLE CONTRACT)
   ↓
C++ Wrapper
   ↓
MuPDF Engine
   ↓
File System


Now your design is no longer just “using C++.”

It is:

A properly versioned, enterprise-safe binary contract system.

1️⃣ Executive Summary

Your architecture is strong and already aligned with enterprise-grade principles:

Layered separation

Stable C ABI contract

Opaque handles

Memory ownership clarity

Version enforcement

Phase-based risk rollout

However, to elevate this from well-designed system to enterprise-hardened product, the following critical improvements must be implemented.

This document defines those improvements.

2️⃣ Native Layer Hardening (Critical)
2.1 Full Crash Containment

Every exported ABI function must:

extern "C" __declspec(dllexport)
int pdf_open(...)
{
    try {
        // implementation
    }
    catch (...) {
        set_error("Unhandled internal exception");
        return PDF_ERROR_INTERNAL;
    }
}

Requirements:

Catch all exceptions at ABI boundary

No C++ exception ever crosses boundary

All errors converted to numeric error codes

Thread-local error storage only

No static mutable global state

2.2 Defensive Input Validation

Native layer must assume all input is hostile.

Validate:

Null pointers

Page number bounds

File path normalization

Maximum file size

Maximum page count

Integer overflow risks

Buffer size overflow risks

Enterprise rule:

Never trust the managed layer blindly.

2.3 Atomic Save Protocol (Mandatory)

Never overwrite original files directly.

Safe save flow:

Write to temporary file

Validate written file

Atomically replace original

Rollback if failure

Example:

original.pdf
original.pdf.tmp


Use OS atomic replace where possible.

Data corruption is unacceptable in enterprise environments.

3️⃣ Engine Isolation & Threading Guarantees
3.1 Context Isolation

Define clearly:

One fz_context per document

No shared mutable global state

No global caches unless thread-safe

3.2 Document Handle Rules

Define contract:

Same document_handle is NOT thread-safe

Different document_handles ARE thread-safe

Rendering is reentrant only per separate handle

Document this explicitly in ABI contract.

Undefined behavior destroys enterprise trust.

4️⃣ ABI Contract Strengthening
4.1 Capability Negotiation (Future-Proofing)

Add:

int pdf_get_capabilities(uint64_t* flags);


Example flags:

PDF_CAP_ENCRYPTION
PDF_CAP_SIGNATURE
PDF_CAP_REDACTION
PDF_CAP_INCREMENTAL_SAVE


This prevents version confusion when adding features.

4.2 ABI Stability Enforcement

Create automated ABI regression testing:

Verify exported symbols

Verify calling convention

Verify struct size & alignment

Verify pointer sizes (x64 only)

Never rely on manual verification.

4.3 Struct Evolution Policy

Rules:

Never modify existing struct layout

Never change struct packing

If change required → create new struct with suffix _v2

Bump ABI version only when absolutely necessary

ABI is permanent once shipped.

5️⃣ Memory Safety & Diagnostics
5.1 Leak Detection

Enable in CI:

AddressSanitizer (ASAN)

Valgrind (if applicable)

Debug heap guards

5.2 Buffer Ownership Table (Enforced)
Resource	Allocated By	Freed By
Document Handle	C++	pdf_close
Render Buffer	C++	pdf_free_buffer
Returned Strings	C++	pdf_free_string
Input Strings	C#	CLR

Golden rule:

Memory freed by same layer that allocated it.

6️⃣ Logging Architecture Upgrade

Current: pdf_set_logger(callback)

Improve to:

Log levels (DEBUG, INFO, WARN, ERROR)

Structured logging format

Context tagging (document ID, thread ID)

Optional file logging

Performance-safe (no blocking calls)

Example:

typedef void (*pdf_log_callback)(
    int level,
    const char* message,
    const char* document_id
);


Never log sensitive data by default.

7️⃣ Security Hardening
7.1 Path Safety

Normalize paths

Block directory traversal

Restrict network/UNC paths (if offline product)

Reject invalid Unicode paths safely

7.2 Resource Limits

Define upper limits:

Max file size

Max page count

Max render resolution

Max image buffer size

Prevents denial-of-service scenarios.

8️⃣ Mutation Architecture Upgrade (C# Layer)

Current model: direct entity mutation.

Enterprise improvement:

Adopt command-based mutation:

DocumentCommandResult AddText(AddTextCommand command);


Advantages:

Auditable change tracking

Easier undo/redo

Safer mutation control

Better validation pipeline

Enterprise systems minimize direct state mutation.

9️⃣ Regression & Compatibility Strategy

Architecture alone is not enough.

You need:

9.1 PDF Corpus Testing

Maintain:

1,000+ real-world PDF samples

Encrypted PDFs

Corrupted PDFs

Large PDFs

Edge-case PDFs

Run automated regression tests on every build.

9.2 Fuzz Testing

Apply fuzz testing to:

pdf_open()

pdf_render_page()

pdf_extract_text()

PDF parsing is a known attack surface.

9.3 ABI Compatibility Testing

Before release:

Load old version DLL

Load new version DLL

Validate identical behavior for existing functions

Backward compatibility must be proven.

🔟 Documentation Hardening

Define:

Explicit thread safety rules

Explicit ownership rules

Explicit error code table

Explicit supported OS versions

Explicit supported architecture (x64 only)

Enterprise stability depends on clarity, not assumptions.

1️⃣1️⃣ Deployment & Upgrade Strategy

Define:

DLL version pinning

Engine/UI compatibility matrix

Upgrade rollback mechanism

Graceful startup failure on mismatch

Never allow silent ABI mismatch.

1️⃣2️⃣ Operational Readiness Checklist

Before enterprise release:

 Crash containment verified

 Atomic save implemented

 Memory leak tests clean

 ABI regression test automated

 Fuzz testing executed

 Thread-safety contract documented

 Capability negotiation implemented

 Logging structured and configurable

 Path normalization enforced

 File size limits enforced

🏁 Final Assessment

Your current design is architecturally strong.

To reach enterprise-grade reliability:

Harden native layer

Formalize ABI testing

Add capability negotiation

Implement atomic save

Adopt command-based mutation

Build regression + fuzz infrastructure -->






























*********************************************************************************************************************









# Enterprise PDF Suite

## Entity Relationship Design (ERD) + Phase Architecture Plan

### Enterprise Architecture & ABI Contract Specification

----------

# 1. System Overview

 1. 
This desktop offline PDF suite consists of:
      
      -   **WPF UI** (Presentation Layer)
      
      -   **Application Layer** (C# Core Services)
      
      -   **Native Bridge** (P/Invoke Interop Layer)
      
      -   **Native PDF Engine** (C++ Wrapper + MuPDF)
      
      -   **File System Storage**
      
          The system is strictly layered and fully separated.

----------

# 2. High-Level Component Architecture

			`User ↓
			UI Layer (WPF - MVVM)
			  ↓
			Application Layer (C# Core Services)
			  ↓
			Native Bridge (P/Invoke)
			  ↓
			C ABI Layer (Stable Contract)
			  ↓
			Native Engine (C++ Wrapper)
			  ↓
			MuPDF Engine
			  ↓
			File System (PDF Files)` 

----------

# 3. Core Domain Entities

				## 3.1 Document

				Represents a loaded PDF document.

				Field

				Type

				Description

				DocumentId

				GUID

				Unique ID

				FilePath

				string

				Location on disk

				PageCount

				int

				Total pages

				IsModified

				bool

				Tracks unsaved changes

				Metadata

				DocumentMetadata

				PDF metadata

				Pages

				List<Page>

				Page collection

				**Relationships:**

				-   Document 1 → N Pages
				    
				-   Document 1 → 1 Metadata
    

----------

## 3.2 Page

Field

Type

Description

PageNumber

int

Index

Width

float

Page width

Height

float

Page height

Rotation

int

Rotation angle

Elements

List<PageElement>

Page objects

**Relationship:**

-   Page 1 → N PageElements
    

----------

## 3.3 PageElement (Abstract)

Base entity for all objects placed on page.

Field

Type

ElementId

GUID

PositionX

float

PositionY

float

Width

float

Height

float

ZIndex

int

### Inheritance

`PageElement ├── TextElement ├── ImageElement ├── VectorElement ├── AnnotationElement └── FormElement` 

----------

## 3.4 TextElement

Field

Type

Content

string

FontName

string

FontSize

float

Color

string

IsEmbedded

bool

----------

## 3.5 ImageElement

Field

Type

ImageId

GUID

ResolutionDPI

int

CompressionType

string

OriginalFormat

string

----------

## 3.6 VectorElement

Field

Type

PathData

string

StrokeColor

string

FillColor

string

----------

## 3.7 DocumentMetadata

Field

Type

Title

string

Author

string

Creator

string

CreationDate

DateTime

ModifiedDate

DateTime

----------

# 4. Service Layer

## 4.1 IPdfService

`IPdfService
 ├── MergeDocuments()
 ├── SplitDocument()
 ├── RenderPage()
 ├── AddText()
 ├── AddImage()
 ├── ReplaceImage()
 ├── ResizePage()
 ├── RotatePage()
 ├── ExtractText()
 └── SaveDocument()` 

**Implementation:**

`NativePdfService → uses NativeBridge` 

----------

# 5. Native Layer (C++)

## 5.1 PdfEngine (Core Class)

**Responsibilities:**

-   Load document
    
-   Modify document
    
-   Render page
    
-   Save document
    

**Relationships:**

`PdfEngine
 ├── fz_context (MuPDF)
 ├── fz_document
 └── fz_page` 

No STL types cross the ABI boundary.

----------

# 6. Phase-by-Phase Development Plan

----------

## PHASE 1 — Foundation

### Features

-   Load PDF
    
-   Render page preview
    
-   Merge PDFs
    
-   Split PDFs
    
-   Rotate pages
    
-   Image → PDF conversion
    

### Native API Surface

`pdf_open() pdf_close() pdf_render_page() pdf_merge() pdf_split() pdf_rotate() pdf_save()` 

**Goal:** Stable rendering + safe file manipulation.

----------

## PHASE 2 — Content Overlay Editing

### Features

-   Add text
    
-   Add image/logo
    
-   Watermark
    
-   Page resizing
    
-   Extract text
    
-   Extract images
    

### Native Additions

`pdf_add_text() pdf_add_image() pdf_resize_page() pdf_extract_text() pdf_extract_images()` 

**Goal:** Non-destructive overlay editing.

----------

## PHASE 3 — Structural Editing

### Features

-   Replace image
    
-   Delete element
    
-   Move element
    
-   Basic text replacement
    
-   Annotation system
    

### Native Additions

`pdf_replace_image() pdf_delete_object() pdf_modify_text()` 

**Risk Level:** Medium–High

----------

## PHASE 4 — Enterprise Features

### Features

-   Digital signatures
    
-   Encryption
    
-   Password protection
    
-   Redaction
    
-   Metadata editing
    
-   Bookmark editing
    
-   Incremental save
    

### Native Additions

`pdf_sign() pdf_encrypt() pdf_redact() pdf_set_metadata()` 

----------

## PHASE 5 — Professional Editing Layer

### Features

-   Drag & drop editing
    
-   Bounding box detection
    
-   Smart layout preservation
    
-   Font substitution engine
    
-   Advanced compression tuning
    

High complexity. Requires coordinate mapping system.

----------

# 7. Memory Ownership Rules

Layer

Responsibility

C++

Allocates & frees native buffers

C#

Never frees native memory directly

Bridge

Marshals only

Golden Rule:

> Memory must be freed by the same layer that allocated it.

----------

# 8. Threading Model

-   Each document_handle is isolated
    
-   No global state
    
-   UI calls async tasks
    
-   Native engine avoids shared mutable state
    

Contract:

-   Same handle → NOT thread-safe
    
-   Different handles → thread-safe
    

----------

# 9. Versioning Strategy

Native DLL exposes:

`pdf_get_abi_version() pdf_get_api_version()` 

C# validates at startup.

Mismatch → application refuses to run.

----------

# 10. Native ABI Layer Design (C Boundary Contract)

## 10.1 ABI Principles

-   Pure C ABI
    
-   No STL types
    
-   No C++ exceptions across boundary
    
-   POD structs only
    
-   Explicit struct packing
    
-   Fixed calling convention
    
-   Runtime version enforcement
    

----------

## 10.2 Calling Convention

C++:

`extern  "C" __declspec(dllexport)` 

Calling convention: `__cdecl`

C#:

`[DllImport("PdfSuite.Native.dll", CallingConvention = CallingConvention.Cdecl)]` 

Must never change.

----------

## 10.3 Opaque Handle Pattern

`void* document_handle;` 

Internal:

`struct  PdfDocument {
    fz_context* ctx;
    fz_document* doc;
};` 

C# sees only `IntPtr`.

----------

## 10.4 Error Handling Contract

-   0 → Success
    
-   !=0 → Failure
    

Retrieve error:

`const  char* pdf_get_last_error();` 

Thread-local storage only.

----------

## 10.5 Exported Phase 1 ABI

`int  pdf_open(const  char* path, void** document_handle); int  pdf_close(void* document_handle); int  pdf_render_page(void* document_handle, int page_number, unsigned  char** buffer, int* width, int* height); int  pdf_merge(const  char* file1, const  char* file2, const  char* output); int  pdf_save(void* document_handle); void  pdf_free_buffer(unsigned  char* buffer); const  char* pdf_get_last_error();` 

----------

# 11. Binary Compatibility Strategy

Once released:

-   Never change function signatures
    
-   Never remove exports
    
-   Never change struct layout
    
-   Support x64 only
    
-   Add `_v2` functions if needed
    

ABI is permanent.

----------

# 12. Security Boundaries

Native layer must:

-   Validate input paths
    
-   Validate page numbers
    
-   Guard against buffer overflow
    
-   Prevent null dereference
    
-   Catch all exceptions internally
    
-   Never crash into C#
    

----------

# 13. Logging Boundary

`pdf_set_logger(callback_function);` 

C# registers logger.

Supports unified logging across layers.

----------

# 14. Future-Proofing Extension Mechanism

`int  pdf_execute_command(const  char* command_json);` 

Allows feature expansion without ABI breakage.

----------

# 15. Enterprise Hardening Improvements

## Crash Containment

Wrap every ABI entry in try/catch.

## Defensive Validation

Assume hostile input.

## Atomic Save Protocol

Write → Validate → Atomic Replace → Rollback if failure.

## Capability Negotiation

`pdf_get_capabilities(uint64_t* flags);` 

## Regression & Fuzz Testing

-   1000+ PDF corpus
    
-   Fuzz pdf_open/render
    
-   ABI regression verification
    

## Command-Based Mutation (C#)

Prefer:

`DocumentCommandResult AddText(AddTextCommand cmd);` 

Over direct mutation.

----------

# 16. Final System Vision

At completion, the system supports:

-   Full PDF creation
    
-   Visual editing
    
-   Content manipulation
    
-   Enterprise security
    
-   High-performance rendering
    
-   Offline operation
    
-   Long-term maintainability
    
-   Stable binary contract architecture
    

----------

# Final Architecture

`WPF UI
   ↓
Application Layer (C#)
   ↓
Native Bridge (P/Invoke)
   ↓
C ABI Layer (Stable Contract)
   ↓
C++ Wrapper ↓
MuPDF Engine
   ↓
File System` 

----------

## Closing Principle

In enterprise software:

> Your ABI layer becomes your contract.  
> Once deployed, you cannot break that contract.  
> The ABI is more important than your UI.





*********************************************************************************************************************





















Enterprise-PDF-Suite-Architecture.md

# Enterprise PDF Suite  
## Entity Relationship Design (ERD) + Phase Architecture Plan  
### Enterprise Architecture & ABI Contract Specification

---

# 1. System Overview

This desktop offline PDF suite consists of:

- WPF UI (Presentation Layer)
- Application Layer (C# Core Services)
- Native Bridge (P/Invoke Interop Layer)
- Native PDF Engine (C++ Wrapper + MuPDF)
- File System Storage

The system is strictly layered and fully separated.

---

# 2. High-Level Component Architecture



User
↓
UI Layer (WPF - MVVM)
↓
Application Layer (C# Core Services)
↓
Native Bridge (P/Invoke)
↓
C ABI Layer (Stable Contract)
↓
Native Engine (C++ Wrapper)
↓
MuPDF Engine
↓
File System (PDF Files)


---

# 3. Core Domain Entities

## 3.1 Document

Represents a loaded PDF document.

| Field        | Type              | Description              |
|-------------|------------------|--------------------------|
| DocumentId  | GUID             | Unique ID                |
| FilePath    | string           | Location on disk         |
| PageCount   | int              | Total pages              |
| IsModified  | bool             | Tracks unsaved changes   |
| Metadata    | DocumentMetadata | PDF metadata             |
| Pages       | List<Page>       | Page collection          |

### Relationships

- Document 1 → N Pages
- Document 1 → 1 Metadata

---

## 3.2 Page

| Field      | Type              | Description        |
|------------|------------------|--------------------|
| PageNumber | int              | Index              |
| Width      | float            | Page width         |
| Height     | float            | Page height        |
| Rotation   | int              | Rotation angle     |
| Elements   | List<PageElement>| Page objects       |

### Relationship

- Page 1 → N PageElements

---

## 3.3 PageElement (Abstract)

Base entity for all objects placed on page.

| Field     | Type  |
|----------|-------|
| ElementId| GUID  |
| PositionX| float |
| PositionY| float |
| Width    | float |
| Height   | float |
| ZIndex   | int   |

### Inheritance



PageElement
├── TextElement
├── ImageElement
├── VectorElement
├── AnnotationElement
└── FormElement


---

## 3.4 TextElement

| Field      | Type   |
|------------|--------|
| Content    | string |
| FontName   | string |
| FontSize   | float  |
| Color      | string |
| IsEmbedded | bool   |

---

## 3.5 ImageElement

| Field           | Type   |
|-----------------|--------|
| ImageId         | GUID   |
| ResolutionDPI   | int    |
| CompressionType | string |
| OriginalFormat  | string |

---

## 3.6 VectorElement

| Field       | Type   |
|-------------|--------|
| PathData    | string |
| StrokeColor | string |
| FillColor   | string |

---

## 3.7 DocumentMetadata

| Field        | Type     |
|--------------|----------|
| Title        | string   |
| Author       | string   |
| Creator      | string   |
| CreationDate | DateTime |
| ModifiedDate | DateTime |

---

# 4. Service Layer

## 4.1 IPdfService



IPdfService
├── MergeDocuments()
├── SplitDocument()
├── RenderPage()
├── AddText()
├── AddImage()
├── ReplaceImage()
├── ResizePage()
├── RotatePage()
├── ExtractText()
└── SaveDocument()


Implementation:



NativePdfService → uses NativeBridge


---

# 5. Native Layer (C++)

## 5.1 PdfEngine (Core Class)

### Responsibilities

- Load document
- Modify document
- Render page
- Save document

### Relationships



PdfEngine
├── fz_context (MuPDF)
├── fz_document
└── fz_page


No STL types cross the ABI boundary.

---

# 6. Phase-by-Phase Development Plan

## PHASE 1 — Foundation

### Features

- Load PDF
- Render page preview
- Merge PDFs
- Split PDFs
- Rotate pages
- Image → PDF conversion

### Native API Surface



pdf_open()
pdf_close()
pdf_render_page()
pdf_merge()
pdf_split()
pdf_rotate()
pdf_save()


**Goal:** Stable rendering + safe file manipulation.

---

## PHASE 2 — Content Overlay Editing

### Features

- Add text
- Add image/logo
- Watermark
- Page resizing
- Extract text
- Extract images

### Native Additions



pdf_add_text()
pdf_add_image()
pdf_resize_page()
pdf_extract_text()
pdf_extract_images()


**Goal:** Non-destructive overlay editing.

---

## PHASE 3 — Structural Editing

### Features

- Replace image
- Delete element
- Move element
- Basic text replacement
- Annotation system

### Native Additions



pdf_replace_image()
pdf_delete_object()
pdf_modify_text()


**Risk Level:** Medium–High

---

## PHASE 4 — Enterprise Features

### Features

- Digital signatures
- Encryption
- Password protection
- Redaction
- Metadata editing
- Bookmark editing
- Incremental save

### Native Additions



pdf_sign()
pdf_encrypt()
pdf_redact()
pdf_set_metadata()


---

## PHASE 5 — Professional Editing Layer

### Features

- Drag & drop editing
- Bounding box detection
- Smart layout preservation
- Font substitution engine
- Advanced compression tuning

High complexity. Requires coordinate mapping system.

---

# 7. Memory Ownership Rules

| Layer | Responsibility |
|-------|---------------|
| C++   | Allocates & frees native buffers |
| C#    | Never frees native memory directly |
| Bridge| Marshals only |

**Golden Rule:**  
Memory must be freed by the same layer that allocated it.

---

# 8. Threading Model

- Each document_handle is isolated
- No global state
- UI calls async tasks
- Native engine avoids shared mutable state

### Contract

- Same handle → NOT thread-safe  
- Different handles → thread-safe  

---

# 9. Versioning Strategy

Native DLL exposes:



pdf_get_abi_version()
pdf_get_api_version()


C# validates at startup.  
Mismatch → application refuses to run.

---

# 10. Native ABI Layer Design (C Boundary Contract)

## 10.1 ABI Principles

- Pure C ABI
- No STL types
- No C++ exceptions across boundary
- POD structs only
- Explicit struct packing
- Fixed calling convention
- Runtime version enforcement

---

## 10.2 Calling Convention

C++:



extern "C" __declspec(dllexport)


Calling convention: `__cdecl`

C#:

```csharp
[DllImport("PdfSuite.Native.dll", CallingConvention = CallingConvention.Cdecl)]


Must never change.

10.3 Opaque Handle Pattern
void* document_handle;


Internal:

struct PdfDocument {
    fz_context* ctx;
    fz_document* doc;
};


C# sees only IntPtr.

10.4 Error Handling Contract

0 → Success

!= 0 → Failure

Retrieve error:

const char* pdf_get_last_error();


Thread-local storage only.

10.5 Exported Phase 1 ABI
int pdf_open(const char* path, void** document_handle);
int pdf_close(void* document_handle);
int pdf_render_page(void* document_handle,
                    int page_number,
                    unsigned char** buffer,
                    int* width,
                    int* height);
int pdf_merge(const char* file1,
              const char* file2,
              const char* output);
int pdf_save(void* document_handle);
void pdf_free_buffer(unsigned char* buffer);
const char* pdf_get_last_error();

11. Binary Compatibility Strategy

Once released:

Never change function signatures

Never remove exports

Never change struct layout

Support x64 only

Add _v2 functions if needed

ABI is permanent.

12. Security Boundaries

Native layer must:

Validate input paths

Validate page numbers

Guard against buffer overflow

Prevent null dereference

Catch all exceptions internally

Never crash into C#

13. Logging Boundary
pdf_set_logger(callback_function);


C# registers logger.
Supports unified logging across layers.

14. Future-Proofing Extension Mechanism
int pdf_execute_command(const char* command_json);


Allows feature expansion without ABI breakage.

15. Enterprise Hardening Improvements
Crash Containment

Wrap every ABI entry in try/catch.

Defensive Validation

Assume hostile input.

Atomic Save Protocol

Write → Validate → Atomic Replace → Rollback if failure.

Capability Negotiation
pdf_get_capabilities(uint64_t* flags);

Regression & Fuzz Testing

1000+ PDF corpus

Fuzz pdf_open/render

ABI regression verification

Command-Based Mutation (C#)

Prefer:

DocumentCommandResult AddText(AddTextCommand cmd);


Over direct mutation.

16. Final System Vision

At completion, the system supports:

Full PDF creation

Visual editing

Content manipulation

Enterprise security

High-performance rendering

Offline operation

Long-term maintainability

Stable binary contract architecture

Final Architecture
WPF UI
   ↓
Application Layer (C#)
   ↓
Native Bridge (P/Invoke)
   ↓
C ABI Layer (Stable Contract)
   ↓
C++ Wrapper
   ↓
MuPDF Engine
   ↓
File System

Closing Principle

In enterprise software:

Your ABI layer becomes your contract.
Once deployed, you cannot break that contract.
The ABI is more important than your UI.