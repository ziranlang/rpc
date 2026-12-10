#include "zx/json.h"

#include <string.h>

static int is_text(ZxValue value, const char *text) {
  if (value.type != ZX_STRING || value.heap->length != strlen(text)) {
    return 0;
  }
  for (size_t i = 0; i < value.heap->length; i++) {
    if (value.heap->text[i] != (unsigned char)text[i]) {
      return 0;
    }
  }
  return 1;
}

static ZxValue status(ZxRuntime *r, ZxValue value) {
  if (value.type == ZX_OBJECT) {
    ZxValue field = zx_get(r, value, zx_utf8(r, "status"));
    if (is_text(field, "ok") || is_text(field, "missing") ||
        is_text(field, "unavailable") || is_text(field, "conflict") ||
        is_text(field, "invalid")) {
      return field;
    }
  }
  return zx_utf8(r, "failed");
}

static ZxValue unpack(ZxRuntime *r, ZxValue text, ZxValue *data) {
  *data = zx_void();
  if (text.type == ZX_VOID) {
    return zx_utf8(r, "unavailable");
  }
  ZxValue parsed = zx_json_parse(r, text, 1);
  ZxValue value = zx_get(r, parsed, zx_utf8(r, "value"));
  if (value.type == ZX_OBJECT) {
    *data = zx_get(r, value, zx_utf8(r, "data"));
  }
  return status(r, value);
}

static ZxValue reply_status(ZxRuntime *r, ZxValue self, const ZxValue *args,
                            size_t count) {
  (void)self;
  return status(r, count ? args[0] : zx_void());
}

static ZxValue reply(ZxRuntime *r, ZxValue self, const ZxValue *args, size_t count) {
  (void)self;
  ZxValue data;
  ZxValue result = unpack(r, count ? args[0] : zx_void(), &data);
  ZxValue keys[] = {zx_utf8(r, "status"), zx_utf8(r, "data")};
  ZxValue values[] = {result, data};
  return zx_object(r, keys, values, 2);
}

static ZxValue revision_reply(ZxRuntime *r, ZxValue self, const ZxValue *args,
                              size_t count) {
  (void)self;
  ZxValue data;
  ZxValue result = unpack(r, count ? args[0] : zx_void(), &data);
  ZxValue revision = zx_utf8(r, "");
  if (is_text(result, "ok")) {
    ZxValue field =
        data.type == ZX_OBJECT ? zx_get(r, data, zx_utf8(r, "revision")) : zx_void();
    if (field.type == ZX_STRING && field.heap->length) {
      revision = field;
    } else {
      result = zx_utf8(r, "failed");
    }
  }
  ZxValue keys[] = {zx_utf8(r, "status"), zx_utf8(r, "revision")};
  ZxValue values[] = {result, revision};
  return zx_object(r, keys, values, 2);
}

void zx_rpc_reply_register(ZxRuntime *r, void *host) {
  (void)host;
  zx_register_native(r, "rpc.replyStatus", reply_status);
  zx_register_native(r, "rpc.reply", reply);
  zx_register_native(r, "rpc.revisionReply", revision_reply);
}
