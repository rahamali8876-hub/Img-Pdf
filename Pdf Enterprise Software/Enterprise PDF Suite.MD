Enterprise PDF Suite

Enterprise-grade offline desktop PDF processing suite built with a strictly layered architecture and a stable C ABI contract.

Table of Contents

System Overview

High-Level Architecture

Core Domain Model

Service Layer

Native Engine Architecture

Development Phases

Memory Ownership Rules

Threading Model

Versioning Strategy

Native ABI Contract

Binary Compatibility Policy

Security Boundaries

Logging Integration

Extension Mechanism

Enterprise Hardening

Final System Vision

System Overview

Enterprise PDF Suite is a desktop offline PDF platform composed of:

WPF UI (Presentation Layer)

Application Layer (C# Core Services)

Native Bridge (P/Invoke Interop Layer)

Native PDF Engine (C++ Wrapper + MuPDF)

File System Storage

The architecture is strictly layered and fully separated.

High-Level Architecture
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

Core Domain Model
Document

Represents a loaded PDF document.

Field	Type	Description
DocumentId	GUID	Unique ID
FilePath	string	Location on disk
PageCount	int	Total pages
IsModified	bool	Tracks unsaved changes
Metadata	DocumentMetadata	PDF metadata
Pages	List<Page>	Page collection

Relationships

Document → 1:N Pages

Document → 1:1 Metadata

Page
Field	Type	Description
PageNumber	int	Index
Width	float	Page width
Height	float	Page height
Rotation	int	Rotation angle
Elements	List<PageElement>	Page objects

Relationship

Page → 1:N PageElements

PageElement (Abstract)

Base entity for all page objects.

Field	Type
ElementId	GUID
PositionX	float
PositionY	float
Width	float
Height	float
ZIndex	int
Inheritance Hierarchy
PageElement
 ├── TextElement
 ├── ImageElement
 ├── VectorElement
 ├── AnnotationElement
 └── FormElement

TextElement
Field	Type
Content	string
FontName	string
FontSize	float
Color	string
IsEmbedded	bool
ImageElement
Field	Type
ImageId	GUID
ResolutionDPI	int
CompressionType	string
OriginalFormat	string
VectorElement
Field	Type
PathData	string
StrokeColor	string
FillColor	string
DocumentMetadata
Field	Type
Title	string
Author	string
Creator	string
CreationDate	DateTime
ModifiedDate	DateTime
Service Layer
IPdfService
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

Native Engine Architecture
PdfEngine (C++ Core)

Responsibilities

Load document

Modify document

Render page

Save document

Composition

PdfEngine
 ├── fz_context (MuPDF)
 ├── fz_document
 └── fz_page


No STL types cross the ABI boundary.

Development Phases
Phase 1 — Foundation

Features:

Load PDF

Render page preview

Merge PDFs

Split PDFs

Rotate pages

Image → PDF conversion

Native API

pdf_open()
pdf_close()
pdf_render_page()
pdf_merge()
pdf_split()
pdf_rotate()
pdf_save()


Goal: Stable rendering + safe file manipulation.

Phase 2 — Content Overlay Editing

Features:

Add text

Add image/logo

Watermark

Page resizing

Extract text

Extract images

Native Additions

pdf_add_text()
pdf_add_image()
pdf_resize_page()
pdf_extract_text()
pdf_extract_images()


Goal: Non-destructive overlay editing.

Phase 3 — Structural Editing

Features:

Replace image

Delete element

Move element

Basic text replacement

Annotation system

Native Additions

pdf_replace_image()
pdf_delete_object()
pdf_modify_text()


Risk Level: Medium–High

Phase 4 — Enterprise Features

Features:

Digital signatures

Encryption

Password protection

Redaction

Metadata editing

Bookmark editing

Incremental save

Native Additions

pdf_sign()
pdf_encrypt()
pdf_redact()
pdf_set_metadata()

Phase 5 — Professional Editing Layer

Features:

Drag & drop editing

Bounding box detection

Smart layout preservation

Font substitution engine

Advanced compression tuning

High complexity. Requires coordinate mapping system.

Memory Ownership Rules
Layer	Responsibility
C++	Allocates & frees native buffers
C#	Never frees native memory directly
Bridge	Marshals only

Golden Rule

Memory must be freed by the same layer that allocated it.

Threading Model

Each document_handle is isolated

No global state

UI calls async tasks

Native engine avoids shared mutable state

Contract

Same handle → NOT thread-safe

Different handles → Thread-safe

Versioning Strategy

Native DLL exposes:

pdf_get_abi_version()
pdf_get_api_version()


C# validates at startup.

Mismatch → Application refuses to run.

Native ABI Contract
ABI Principles

Pure C ABI

No STL types

No C++ exceptions across boundary

POD structs only

Explicit struct packing

Fixed calling convention

Runtime version enforcement

Calling Convention

C++:

extern "C" __declspec(dllexport)


Calling convention: __cdecl

C#:

[DllImport("PdfSuite.Native.dll", CallingConvention = CallingConvention.Cdecl)]


Must never change.

Opaque Handle Pattern
void* document_handle;


Internal:

struct PdfDocument {
    fz_context* ctx;
    fz_document* doc;
};


C# sees only IntPtr.

Error Handling

0 → Success

!=0 → Failure

Retrieve error:

const char* pdf_get_last_error();


Thread-local storage only.

Phase 1 Exported ABI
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

Binary Compatibility Policy

Once released:

Never change function signatures

Never remove exports

Never change struct layout

Support x64 only

Add _v2 functions if needed

ABI is permanent.

Security Boundaries

Native layer must:

Validate input paths

Validate page numbers

Guard against buffer overflow

Prevent null dereference

Catch all exceptions internally

Never crash into C#

Logging Integration
pdf_set_logger(callback_function);


C# registers logger.

Supports unified logging across layers.

Extension Mechanism
int pdf_execute_command(const char* command_json);


Allows feature expansion without ABI breakage.

Enterprise Hardening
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

Fuzz pdf_open / pdf_render

ABI regression verification

Command-Based Mutation (C#)

Prefer:

DocumentCommandResult AddText(AddTextCommand cmd);


Over direct mutation.

Final System Vision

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