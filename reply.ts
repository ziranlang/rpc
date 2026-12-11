import { zx_rpc_reply_status, zx_rpc_reply, zx_rpc_revision_reply } from "./reply.c";

export type Status =
  "failed" | "ok" | "missing" | "unavailable" | "conflict" | "invalid";

export interface Reply {
  status: Status;
  data: unknown;
}

export const replyStatus = zx_rpc_reply_status as (value: unknown) => Status;
export const reply = zx_rpc_reply as (text: string | undefined) => Reply;
export const revisionReply = zx_rpc_revision_reply as (text: string | undefined) => {
  status: Status;
  revision: string;
};
