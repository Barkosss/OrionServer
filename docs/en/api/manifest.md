# GET /api/manifest

Returns the current server manifest.

The manifest describes the files available for download and contains the information required by a client to determine whether its local files need to be updated.

## Request

```http
GET /api/manifest
```

No request body is required.

## Response

### `200 OK`

```json
{
  "chunk_size": 1048576,
  "files": [
    {
      "filename": "example.jar",
      "size": 12345678,
      "hash": "sha256...",
      "chunk_hashes": [
        "sha256...",
        "sha256...",
        "sha256..."
      ]
    }
  ]
}
```

## Response fields

### Root object

| Field        | Type    | Required | Description                            |
| ------------ | ------- | -------- | -------------------------------------- |
| `chunk_size` | integer | Yes      | Size of a single chunk in bytes.       |
| `files`      | array   | Yes      | List of files available on the server. |

### File object

| Field          | Type             | Required | Description                                            |
| -------------- | ---------------- | -------- | ------------------------------------------------------ |
| `filename`     | string           | Yes      | File name used by the client to identify the file.     |
| `size`         | integer          | Yes      | Full file size in bytes.                               |
| `hash`         | string           | Yes      | Hash of the complete file.                             |
| `chunk_hashes` | array of strings | Yes      | Hashes of individual chunks in their sequential order. |

The chunk index corresponds to the position of the hash in `chunk_hashes`.

For example:

```json
{
  "chunk_hashes": [
    "hash_of_chunk_0",
    "hash_of_chunk_1",
    "hash_of_chunk_2"
  ]
}
```

The file therefore contains three chunks:

```text
0 → hash_of_chunk_0
1 → hash_of_chunk_1
2 → hash_of_chunk_2
```

The number of chunks is determined by:

```text
chunk_count = chunk_hashes.length
```

`chunk_count` is therefore not transmitted separately.

## Client update process

The client is responsible for comparing the manifest with its local files.

The client should:

1. Download the manifest.
2. Compare the server file list with the local file list.
3. Identify files that are no longer present in the manifest.
4. Remove obsolete local files.
5. Identify files missing locally.
6. Mark missing files for full download.
7. Compare hashes of existing files.
8. For modified files, compare local chunk hashes with `chunk_hashes`.
9. Determine which chunks need to be downloaded.
10. Create a download plan.
11. Send the required download requests to `/api/download`.

The server does not perform this comparison.

## Errors

### `500 Internal Server Error`

The server failed to generate the manifest.

Example:

```json
{
  "error": "internal_error",
  "message": "Failed to generate manifest"
}
```
