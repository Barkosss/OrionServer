# POST /api/download

Requests one or more files or parts of files from the server.

The client is responsible for determining which files and chunks it needs after comparing its local files with the server manifest.

The server executes the requested download operation and does not determine the client's update plan.

## Request

```http
POST /api/download
Content-Type: application/json
```

### Request body

```json
{
  "files": [
    {
      "filename": "example.jar",
      "download": {
        "type": "full"
      }
    },
    {
      "filename": "another.jar",
      "download": {
        "type": "chunks",
        "ranges": [
          {
            "from": 5,
            "count": 3
          },
          {
            "from": 20,
            "count": 4
          }
        ]
      }
    }
  ]
}
```

## Root fields

| Field   | Type  | Required | Description                              |
| ------- | ----- | -------- | ---------------------------------------- |
| `files` | array | Yes      | List of files or file parts to download. |

The `files` array may contain multiple download requests.

## File object

| Field      | Type   | Required | Description                                  |
| ---------- | ------ | -------- | -------------------------------------------- |
| `filename` | string | Yes      | Name of the requested file.                  |
| `download` | object | Yes      | Describes how the file should be downloaded. |

### `filename`

The name of the file requested from the server.

The server must validate the filename and must not allow it to access files outside the configured files directory.

Path traversal attempts such as:

```text
../config.yaml
../../etc/passwd
```

must be rejected.

## Download object

| Field  | Type   | Required | Description      |
| ------ | ------ | -------- | ---------------- |
| `type` | string | Yes      | Download method. |

Supported values:

```text
full
chunks
```

### Full download

Requests the complete file.

```json
{
  "filename": "example.jar",
  "download": {
    "type": "full"
  }
}
```

The server returns the complete contents of the requested file.

### Chunk download

Requests one or more consecutive ranges of chunks.

```json
{
  "filename": "example.jar",
  "download": {
    "type": "chunks",
    "ranges": [
      {
        "from": 5,
        "count": 3
      },
      {
        "from": 20,
        "count": 4
      }
    ]
  }
}
```

## Chunk ranges

Each range is represented by an object containing `from` and `count`.

| Field   | Type    | Required | Description                               |
| ------- | ------- | -------- | ----------------------------------------- |
| `from`  | integer | Yes      | Index of the first chunk to download.     |
| `count` | integer | Yes      | Number of consecutive chunks to download. |

Chunk indices are zero-based.

For example:

```json
{
  "from": 5,
  "count": 3
}
```

requests:

```text
5
6
7
```

The range therefore starts at `from` and contains exactly `count` chunks.

### Multiple ranges

Multiple ranges may be specified in the `ranges` array.

```json
{
  "ranges": [
    {
      "from": 5,
      "count": 3
    },
    {
      "from": 20,
      "count": 4
    }
  ]
}
```

This requests:

```text
5, 6, 7
20, 21, 22, 23
```

Ranges should not overlap.

## Downloading a complete file using chunks

A client that supports only chunk-based downloading can request the entire file by requesting a range containing all chunks.

For example, if a file contains 128 chunks:

```json
{
  "filename": "example.jar",
  "download": {
    "type": "chunks",
    "ranges": [
      {
        "from": 0,
        "count": 128
      }
    ]
  }
}
```

This requests chunks:

```text
0 ... 127
```

No special value such as `"all"` or an empty array is used to represent a complete file.

## Chunk range validation

The server must validate every requested range.

For a file containing `chunk_count` chunks:

```text
from >= 0
count > 0
from + count <= chunk_count
```

For example, if a file contains 100 chunks:

```json
{
  "from": 98,
  "count": 3
}
```

is invalid because it requests chunks `98`, `99`, and `100`, while the last valid chunk index is `99`.

## Response

The response format depends on the requested download type.

### Full download

The server returns the raw contents of the requested file.

The response should include the appropriate `Content-Type` and `Content-Length` headers.

### Chunk download

The server returns the requested chunks.

The response must contain enough information for the client to determine which returned data belongs to which requested chunk and reconstruct the original file.

The exact binary response format for multiple chunks is defined by the download protocol implementation.

## Errors

### `400 Bad Request`

The request body contains invalid JSON.

```json
{
  "error": "invalid_json",
  "message": "Request body contains invalid JSON"
}
```

### `422 Unprocessable Entity`

The JSON is valid, but the request does not match the required structure.

Possible error codes:

```text
missing_field
invalid_type
invalid_value
invalid_structure
```

Example:

```json
{
  "error": "invalid_type",
  "message": "Field 'files' must be an array"
}
```

### `404 Not Found`

The requested file does not exist on the server.

```json
{
  "error": "file_not_found",
  "message": "Requested file does not exist"
}
```

### `416 Range Not Satisfiable`

A requested chunk range is outside the bounds of the file.

```json
{
  "error": "invalid_chunk_range",
  "message": "Requested chunk range is outside the file bounds"
}
```

### `500 Internal Server Error`

The server failed while processing the download request.

```json
{
  "error": "internal_error",
  "message": "Failed to process download request"
}
```

## Examples

### Download one file completely

```json
{
  "files": [
    {
      "filename": "example.jar",
      "download": {
        "type": "full"
      }
    }
  ]
}
```

### Download selected parts of one file

```json
{
  "files": [
    {
      "filename": "example.jar",
      "download": {
        "type": "chunks",
        "ranges": [
          {
            "from": 10,
            "count": 3
          },
          {
            "from": 50,
            "count": 2
          }
        ]
      }
    }
  ]
}
```

This requests:

```text
10, 11, 12
50, 51
```

### Download multiple files

```json
{
  "files": [
    {
      "filename": "create.jar",
      "download": {
        "type": "full"
      }
    },
    {
      "filename": "fabric-api.jar",
      "download": {
        "type": "chunks",
        "ranges": [
          {
            "from": 5,
            "count": 3
          }
        ]
      }
    }
  ]
}
```

## Client workflow

The client should first request `/api/manifest` and compare the manifest with its local files.

The client then creates a download plan:

```text
Server manifest
      +
Local files
      ↓
    Compare
      ↓
Download plan
      ↓
POST /api/download
```

The `/api/download` endpoint does not perform the comparison and does not determine which files or chunks the client needs.
