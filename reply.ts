import { native } from "ziran/host";

export type Status =
  "failed" | "ok" | "missing" | "unavailable" | "conflict" | "invalid";

export interface Reply {
  status: Status;
  data: unknown;
}

export const replyStatus: (value: unknown) => Status = native("rpc.replyStatus");
export const reply: (text: string | undefined) => Reply = native("rpc.reply");
export const revisionReply: (text: string | undefined) => {
  status: Status;
  revision: string;
} = native("rpc.revisionReply");
