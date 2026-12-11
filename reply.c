#include <ziran_value.h>

static zx_value get(zx_value object, const char *key) {
  return zxv_get(object, zxv_string(key));
}

static int object(zx_value value) {
  return !zxv_equal(value, zxv_null()) && !zxv_is_array(value) &&
         zxv_equal(zxv_typeof(value), zxv_string("object"));
}

zx_value zx_rpc_reply_status(zx_value value) {
  if (object(value)) {
    zx_value field = get(value, "status");
    static const char *const names[] = {"ok", "missing", "unavailable", "conflict",
                                        "invalid"};
    for (unsigned i = 0; i < sizeof names / sizeof *names; i++) {
      if (zxv_equal(field, zxv_string(names[i]))) {
        return field;
      }
    }
  }
  return zxv_string("failed");
}

zx_value zx_rpc_reply(zx_value text) {
  zx_value status, data = zxv_undefined();
  if (zxv_equal(text, zxv_undefined())) {
    status = zxv_string("unavailable");
  } else {
    zx_value parsed = zxv_json_parse_safe(text);
    zx_value value = get(parsed, "value");
    if (object(value)) {
      data = get(value, "data");
    }
    status = zx_rpc_reply_status(value);
  }
  zx_value result = zxv_object();
  zxv_set(result, zxv_string("status"), status);
  zxv_set(result, zxv_string("data"), data);
  return result;
}

zx_value zx_rpc_revision_reply(zx_value text) {
  zx_value reply = zx_rpc_reply(text);
  zx_value status = get(reply, "status"), revision = zxv_string("");
  if (zxv_equal(status, zxv_string("ok"))) {
    zx_value data = get(reply, "data");
    zx_value field = object(data) ? get(data, "revision") : zxv_undefined();
    if (zxv_is_string(field) && zxv_length(field)) {
      revision = field;
    } else {
      status = zxv_string("failed");
    }
  }
  zx_value result = zxv_object();
  zxv_set(result, zxv_string("status"), status);
  zxv_set(result, zxv_string("revision"), revision);
  return result;
}
