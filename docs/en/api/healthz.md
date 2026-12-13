# GET /api/healthz

Checks whether the OrionServer instance is running and able to accept requests.

## Request

```http
GET /api/healthz
```

No request body is required.

## Response

### `200 OK`

```json
{
  "status": "ok"
}
```

The response indicates that the server is running normally.

## Errors

This endpoint does not define an application-level error response.

If the server is unavailable or cannot accept the request, the client should treat the request as failed.

## Purpose

`/api/healthz` is intended for:

* checking server availability;
* monitoring;
* administration;
* debugging network connectivity.

It is not used during the file update process itself.
